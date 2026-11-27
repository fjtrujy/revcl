#!/usr/bin/env python3
"""Recover pinned historical link inputs from the established Knoppix archive.

Package-managed inputs require the installed manifest and pinned SHA-256.
Binutils lacks an installed MD5 manifest in this image: its three files are
pinned archive extractions, not independently package-authenticated files.
No executable is run by this recovery tool.
"""
import argparse
import hashlib
import json
from pathlib import Path

import recover_debian_0pre3 as archive

CONFIG = Path(__file__).resolve().parents[1] / 'config/period_link_inputs.json'


def checked_file(root, path, digest, reader=None):
    relative = Path(path)
    if relative.is_absolute() or '..' in relative.parts:
        raise ValueError('invalid archive path: ' + path)
    dest = root / relative
    if dest.exists():
        data = dest.read_bytes()
    else:
        if reader is None:
            raise ValueError('missing recovered input: ' + path)
        data = reader(path)
    if hashlib.sha256(data).hexdigest() != digest:
        raise ValueError('SHA-256 mismatch: ' + path)
    if not dest.exists():
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_bytes(data)
    return data


def recover(root, config, reader=None):
    manifests = {}
    for path, digest in config['manifests'].items():
        data = checked_file(root, path, digest, reader)
        manifests[path] = {name.strip(): checksum for checksum, name in
                           (line.split(maxsplit=1) for line in data.decode().splitlines())}
    for path, record in config['files'].items():
        data = checked_file(root, path, record['sha256'], reader)
        manifest = record['manifest']
        if manifest is not None:
            if hashlib.md5(data).hexdigest() != manifests[manifest].get(path):
                raise ValueError('installed package MD5 mismatch: ' + path)
        print(record['sha256'], path,
              'package manifest' if manifest else 'archive-only provenance')
    return len(config['files'])


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--out', required=True, type=Path)
    ap.add_argument('--verify-only', action='store_true')
    ap.add_argument('--url', default=archive.URL)
    args = ap.parse_args()
    config = json.loads(CONFIG.read_text())
    iso = None
    def read(path):
        nonlocal iso
        if iso is None:
            iso = archive.make_reader(args.url)
        return iso.file(path)
    count = recover(args.out, config, None if args.verify_only else read)
    print(f'{count} pinned period link inputs verified; final ELF identity unproven')


if __name__ == '__main__':
    main()
