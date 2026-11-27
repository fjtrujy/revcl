"""Offline controls for period linker input provenance."""
import contextlib
import hashlib
import io
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'scripts'))
from recover_period_link_inputs import recover


class PeriodLinkInputsTests(unittest.TestCase):
    def test_pinned_input_and_manifest(self):
        data = b'crt fixture'
        manifest = hashlib.md5(data).hexdigest().encode() + b'  usr/lib/crt.o\n'
        payloads = {'manifest': manifest, 'usr/lib/crt.o': data}
        cfg = {'manifests': {'manifest': hashlib.sha256(manifest).hexdigest()},
               'files': {'usr/lib/crt.o': {'sha256': hashlib.sha256(data).hexdigest(),
                                          'manifest': 'manifest'}}}
        with tempfile.TemporaryDirectory() as td, contextlib.redirect_stdout(io.StringIO()):
            root = Path(td)
            self.assertEqual(recover(root, cfg, payloads.__getitem__), 1)
            self.assertEqual(recover(root, cfg), 1)
            (root / 'usr/lib/crt.o').write_bytes(b'changed')
            with self.assertRaisesRegex(ValueError, 'SHA-256 mismatch'):
                recover(root, cfg)

    def test_manifest_mismatch_not_accepted_by_sha_alone(self):
        data = b'library fixture'
        manifest = b'0' * 32 + b'  lib/libc.so\n'
        cfg = {'manifests': {'manifest': hashlib.sha256(manifest).hexdigest()},
               'files': {'lib/libc.so': {'sha256': hashlib.sha256(data).hexdigest(),
                                        'manifest': 'manifest'}}}
        with tempfile.TemporaryDirectory() as td, contextlib.redirect_stdout(io.StringIO()):
            with self.assertRaisesRegex(ValueError, 'package MD5 mismatch'):
                recover(Path(td), cfg, {'manifest': manifest, 'lib/libc.so': data}.__getitem__)


if __name__ == '__main__':
    unittest.main()
