#!/usr/bin/env python3
"""Extract the archived January 2004 Debian GCC binaries and development headers.

Read only relevant byte ranges of the February 9 Knoppix ISO. Nothing is
mounted or executed. The known executable hashes and package manifest hashes
are pinned; headers are checked against the pinned installed MD5 manifest.
This is archival provenance, not a signed Debian package authentication.
"""
import argparse
import functools
import hashlib
from pathlib import Path
import struct
import urllib.request
import zlib

URL = ('https://archive.org/download/knoppix-v-3.3-2004-02-09-en/'
       'KNOPPIX_V3.3-2004-02-09-EN.iso')
ISO_SIZE = 733800448
SECTOR = 2048
FILES = {
    'usr/lib/gcc-lib/i486-linux/3.3.3/cc1plus':
        '8b043cac489ce79af10b684a9d6eeb0e27e9b673b09976ceb2de15661a7dfdb5',
    'usr/bin/g++-3.3':
        'f02049d55a1c56dc26fa58338921037c2dd7a64fdcf1f19871fddc88bd599f7e',
    'usr/lib/gcc-lib/i486-linux/3.3.3/specs':
        '311451e0a70368b561bf87e0935bd1f82d18b1205abc0ffe16bdce64a64dfdf2',
    'var/lib/dpkg/status':
        'ae63d2bb127f5fb6eb73ddc0d8fd71d2f071b0515b0aee2c9278fc951fe53631',
    'var/lib/dpkg/info/g++-3.3.md5sums':
        'bfe40ae8dda895a9e79391fb5f896800f4f7c4b59b950e3a077ad4cc96d2fe87',
    'var/lib/dpkg/info/libstdc++5-3.3-dev.md5sums':
        '65a624a7b8bc7e6c9396c27b89c3689418bb746295e18121df195e2ed9dceecf',
    'var/lib/dpkg/info/gcc-3.3.md5sums':
        'c9c99ddb15bfce2f1abe3bc9d48820fd68b3cb86592cd436314ff3991f2717f1',
}


LIBC_MANIFEST = "var/lib/dpkg/info/libc6-dev.md5sums"
LIBC_MANIFEST_SHA256 = "dfeb87b7acda1dfb792266e18105bbb876afa315a3cf880ae772f61968670d56"


def require(condition, message):
    if not condition:
        raise ValueError(message)


def u32(data, offset):
    return struct.unpack_from('<I', data, offset)[0]


class ISO:
    def __init__(self, read):
        self.read = read
        pvd = read(16 * SECTOR, SECTOR)
        require(pvd[:7] == b'\x01CD001\x01', 'invalid ISO primary descriptor')
        self.root = u32(pvd, 158), u32(pvd, 166)

    @functools.lru_cache(maxsize=64)
    def entries(self, location):
        lba, size = location
        data = self.read(lba * SECTOR, size)
        entries = {}
        pos = 0
        while pos < len(data):
            length = data[pos]
            if not length:
                pos = (pos // SECTOR + 1) * SECTOR
                continue
            record = data[pos:pos + length]
            pos += length
            require(len(record) >= 34, 'truncated directory record')
            count = record[32]
            name = record[33:33 + count]
            if name in (b'\0', b'\1'):
                continue
            name = name.decode('latin1').split(';')[0]
            # The known image uses Rock Ridge NM names for these directories.
            offset = 33 + count + (count % 2 == 0)
            fragments = []
            while offset + 4 <= len(record):
                tag = record[offset:offset + 2]
                n = record[offset + 2]
                if n < 4 or offset + n > len(record):
                    break
                if tag == b'NM' and n > 5:
                    fragments.append(record[offset + 5:offset + n])
                offset += n
            if fragments:
                name = b''.join(fragments).decode('latin1')
            entries[name] = (u32(record, 2), u32(record, 10), record[25])
        return entries

    def locate(self, path):
        entry = (*self.root, 2)
        for part in path.split('/'):
            require(entry[2] & 2, 'not a directory: ' + path)
            entries = self.entries(entry[:2])
            name = next((name for name in entries if name.lower() == part.lower()), None)
            require(name is not None, 'missing ISO path: ' + path)
            entry = entries[name]
        return entry

    def file(self, path):
        lba, size, flags = self.locate(path)
        require(not flags & 2, 'not a file: ' + path)
        return self.read(lba * SECTOR, size)


def make_reader(url):
    @functools.lru_cache(maxsize=64)
    def remote(offset, size):
        if not size:
            return b''
        require(0 <= offset < offset + size <= ISO_SIZE, 'range outside ISO')
        end = offset + size - 1
        request = urllib.request.Request(url, headers={'Range': f'bytes={offset}-{end}'})
        with urllib.request.urlopen(request, timeout=60) as response:
            expected = f'bytes {offset}-{end}/{ISO_SIZE}'
            require(response.status == 206 and response.headers.get('Content-Range') == expected,
                    'archive did not honor requested byte range')
            data = response.read(size + 1)
        require(len(data) == size, 'short archive range')
        return data

    outer = ISO(remote)
    lba, size, _ = outer.locate('KNOPPIX/KNOPPIX')
    start = lba * SECTOR
    head = remote(start, 136)
    block_size, count = struct.unpack_from('>II', head, 128)
    require((start, size, block_size, count) == (1566720, 725800129, 65536, 29897),
            'unexpected cloop geometry')
    index = struct.unpack(f'>{count + 1}Q', remote(start + 136, 8 * (count + 1)))
    require(index[0] == 136 + 8 * (count + 1) and index[-1] == size and
            all(a < b for a, b in zip(index, index[1:])), 'invalid cloop block table')

    def decode(data):
        decoded = zlib.decompress(data)
        require(len(decoded) == block_size, 'unexpected decompressed block size')
        return decoded

    @functools.lru_cache(maxsize=64)
    def block(i):
        return decode(remote(start + index[i], index[i + 1] - index[i]))

    def innerread(offset, size):
        if not size:
            return b''
        require(0 <= offset < offset + size <= count * block_size, 'range outside cloop')
        first, last = offset // block_size, (offset + size - 1) // block_size
        if first == last:
            data = block(first)
        else:
            origin = index[first]
            compressed = remote(start + origin, index[last + 1] - origin)
            data = b''.join(decode(compressed[index[i] - origin:index[i + 1] - origin])
                            for i in range(first, last + 1))
        return data[offset % block_size:offset % block_size + size]

    return ISO(innerread)


def extract_headers(iso, out, manifest, prefix, expected_count, label):
    files = []
    for line in manifest.read_text().splitlines():
        digest, path = line.split(maxsplit=1)
        path = path.strip()
        if not path.startswith(prefix):
            continue
        require('..' not in Path(path).parts, 'invalid header path')
        lba, size, flags = iso.locate(path)
        require(size > 0 and not flags & 2, 'invalid header extent: ' + path)
        files.append((lba * SECTOR, size, digest, path))
    require(len(files) == expected_count, f'unexpected {label} header count')
    files.sort()
    groups = []
    for entry in files:
        if not groups or entry[0] - groups[-1][-1][0] - groups[-1][-1][1] > 65536:
            groups.append([])
        groups[-1].append(entry)
    for group in groups:
        start = group[0][0]
        end = max(offset + size for offset, size, _, _ in group)
        data = iso.read(start, end - start)
        for offset, size, digest, path in group:
            header = data[offset - start:offset - start + size]
            require(hashlib.md5(header).hexdigest() == digest, 'header MD5 mismatch: ' + path)
            dest = out / path
            dest.parent.mkdir(parents=True, exist_ok=True)
            dest.write_bytes(header)
    print(f'Verified {len(files)} archived {label} headers', flush=True)


def extract_runtime_objects(iso, out):
    """Recover the CRT objects from the installed libc6-dev manifest.

    This is archive provenance, not proof of final executable equality.
    """
    manifest = (out / LIBC_MANIFEST).read_text()
    hashes = {path.strip(): digest for digest, path in
              (line.split(maxsplit=1) for line in manifest.splitlines())}
    for name in ('crt1.o', 'crti.o', 'crtn.o'):
        path = 'usr/lib/' + name
        data = iso.file(path)
        require(hashlib.md5(data).hexdigest() == hashes[path],
                'runtime object MD5 mismatch: ' + path)
        dest = out / path
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_bytes(data)
        print(hashlib.sha256(data).hexdigest(), path, flush=True)


def verify_headers(out, manifest, prefix, expected_count):
    count = 0
    for line in manifest.read_text().splitlines():
        digest, path = line.split(maxsplit=1)
        path = path.strip()
        if not path.startswith(prefix):
            continue
        require('..' not in Path(path).parts, 'invalid header path')
        require(hashlib.md5((out / path).read_bytes()).hexdigest() == digest,
                'cached header MD5 mismatch: ' + path)
        count += 1
    require(count == expected_count, 'unexpected cached header count')
    print(f'Verified {count} cached headers', flush=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--out', required=True, type=Path, help='scratch directory for extracted files')
    parser.add_argument('--headers', action='store_true', help='also extract all 186 C++ headers')
    parser.add_argument('--libc-headers', action='store_true', help='also extract all 368 libc6-dev headers')
    parser.add_argument('--runtime-objects', action='store_true',
                        help='extract and authenticate libc6-dev CRT objects')
    parser.add_argument('--url', default=URL, help='alternate mirror of the pinned ISO')
    parser.add_argument('--verify-only', action='store_true', help='verify cached extraction without network access')
    args = parser.parse_args()
    iso = None if args.verify_only else make_reader(args.url)
    files = dict(FILES)
    if args.libc_headers or args.runtime_objects:
        files[LIBC_MANIFEST] = LIBC_MANIFEST_SHA256
    for path, digest in files.items():
        data = (args.out / path).read_bytes() if args.verify_only else iso.file(path)
        require(hashlib.sha256(data).hexdigest() == digest, 'SHA-256 mismatch: ' + path)
        dest = args.out / path
        dest.parent.mkdir(parents=True, exist_ok=True)
        if not args.verify_only:
            dest.write_bytes(data)
        print(digest, path, flush=True)
    if args.verify_only:
        if args.headers:
            verify_headers(args.out, args.out / "var/lib/dpkg/info/libstdc++5-3.3-dev.md5sums", "usr/include/c++/", 186)
        if args.libc_headers:
            verify_headers(args.out, args.out / LIBC_MANIFEST, "usr/include/", 368)
        if args.runtime_objects:
            raise ValueError("Verify runtime objects using recover_period_link_inputs.py --verify-only")
        return
    if args.headers:
        extract_headers(iso, args.out,
                        args.out / 'var/lib/dpkg/info/libstdc++5-3.3-dev.md5sums',
                        'usr/include/c++/', 186, 'C++')
    if args.libc_headers:
        extract_headers(iso, args.out, args.out / LIBC_MANIFEST,
                        'usr/include/', 368, 'libc6-dev')
    if args.runtime_objects:
        extract_runtime_objects(iso, args.out)


if __name__ == '__main__':
    main()
