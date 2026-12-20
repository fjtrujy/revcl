"""Offline controls for the archived development-header extraction."""
import hashlib
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'scripts'))
from recover_debian_0pre3 import extract_headers, SECTOR


class HeaderISO:
    def __init__(self):
        self.data = b'header\n' + bytes(SECTOR - 7) + b'other\n'

    def locate(self, path):
        return {'usr/include/a.h': (0, 7, 0),
                'usr/include/b.h': (1, 6, 0)}[path]

    def read(self, offset, size):
        return self.data[offset:offset + size]


class HeaderExtractionTests(unittest.TestCase):
    def test_extract_and_check_both_headers(self):
        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            manifest = out / 'manifest'
            manifest.write_text(''.join(f'{hashlib.md5(data).hexdigest()}  usr/include/{name}\n'
                                        for name, data in [('a.h', b'header\n'), ('b.h', b'other\n')]))
            extract_headers(HeaderISO(), out, manifest, 'usr/include/', 2, 'test')
            self.assertEqual((out / 'usr/include/a.h').read_bytes(), b'header\n')
            self.assertEqual((out / 'usr/include/b.h').read_bytes(), b'other\n')

    def test_bad_checksum_rejected(self):
        with tempfile.TemporaryDirectory() as directory:
            out = Path(directory)
            manifest = out / 'manifest'
            manifest.write_text('0' * 32 + '  usr/include/a.h\n')
            with self.assertRaisesRegex(ValueError, 'MD5 mismatch'):
                extract_headers(HeaderISO(), out, manifest, 'usr/include/', 1, 'test')
            self.assertFalse((out / 'usr/include/a.h').exists())
