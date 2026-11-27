"""Original file accounting, distinct from reconstructed byte acceptance."""
import csv
from pathlib import Path
import sys
import unittest

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'vuc/scripts'))
import elf_components as components


class ElfComponentsTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.raw, cls.info = components.decomp.load()
        with (ROOT / 'vuc/config/function_status.tsv').open() as source:
            cls.rows = list(csv.DictReader(source, delimiter='\t'))

    def test_disjoint_file_and_virtual_storage_totals(self):
        report = components.inventory(self.raw, self.info, self.rows)
        groups = report['file_byte_categories']
        self.assertEqual(sum(groups.values()), 314338)
        self.assertEqual(sum(groups[k] for k in ('runtime_text',
                         'generated_init_cleanup_text', 'other_named_text',
                         'text_outside_named_extents')), 165440)
        self.assertEqual(groups['unwind_exception_tables'], 12136)
        self.assertEqual(groups['symbol_debug_comment_metadata'], 40645)
        self.assertEqual(report['nobits_virtual_bytes'], 19780)
        self.assertEqual(sum(report['named_text_counts'].values()), 298)
        self.assertIsNone(report['whole_binary_score'])

    def test_missing_and_duplicate_function_rejected(self):
        with self.assertRaisesRegex(ValueError, 'incomplete'):
            components.inventory(self.raw, self.info, self.rows[:-1])
        with self.assertRaisesRegex(ValueError, 'duplicate'):
            components.inventory(self.raw, self.info, self.rows + self.rows[:1])

    def test_overlap_or_changed_extent_rejected(self):
        rows = [dict(x) for x in self.rows]
        row = next(x for x in rows if int(x['elf_size']) > 0)
        row['size'] = str(int(row['size']) + 1)
        with self.assertRaisesRegex(ValueError, 'changed named function extent'):
            components.inventory(self.raw, self.info, rows)


if __name__ == '__main__':
    unittest.main()
