import argparse
from contextlib import redirect_stdout
from io import StringIO
import json
from pathlib import Path
import shutil
import tempfile
import unittest

from tools import handbook


class HandbookTests(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.TemporaryDirectory()
        self.addCleanup(self.directory.cleanup)
        self.root = Path(self.directory.name)
        self.path = self.root / 'basic' / '01_values' / 'value.cpp'
        self.path.parent.mkdir(parents=True)
        self.meta = dict(id='basic.01_values.value', title='变量', standard='c++98',
                         section='01_values', kind='language', tags=['value'], prerequisites=[],
                         references=['https://en.cppreference.com/w/cpp/language/initialization.html'])
        self.code = '#include <cassert>\nint main() { int value = 3; assert(value == 3); }\n'
        self.write()
        self.curriculum = {'version': 1, 'sections': [
            dict(id='01_values', title='变量', track='core', demos=[self.meta['id']])]}
        self.write_curriculum()

    def write(self):
        self.path.write_text('/* demo-meta\n' + json.dumps(self.meta, ensure_ascii=False)
                             + '\n*/\n' + self.code, encoding='utf-8')

    def write_curriculum(self):
        (self.root / 'curriculum.json').write_text(json.dumps(self.curriculum), encoding='utf-8')

    def test_generation_and_stale_detection(self):
        with redirect_stdout(StringIO()):
            handbook.index_or_check('index', self.root)
            handbook.index_or_check('check', self.root)
        self.code += '// revised\n'
        self.write()
        with self.assertRaisesRegex(handbook.HandbookError, 'stale'):
            handbook.index_or_check('check', self.root)

    def test_empty_collection_fails(self):
        self.path.unlink()
        with self.assertRaisesRegex(handbook.HandbookError, 'no CPP'):
            handbook.collect(self.root)

    def test_modern_feature_metadata_rejected_in_basic(self):
        self.meta['standard'] = 'c++11'
        self.write()
        with self.assertRaisesRegex(handbook.HandbookError, 'directory'):
            handbook.collect(self.root)

    def test_old_nested_standard_directory_rejected(self):
        nested = self.path.parent / 'cpp98'
        nested.mkdir()
        self.path = self.path.rename(nested / self.path.name)
        with self.assertRaisesRegex(handbook.HandbookError, 'directory'):
            handbook.collect(self.root)

    def test_line_limit_counts_metadata_and_blanks(self):
        self.code += '\n' * 201
        self.write()
        with self.assertRaisesRegex(handbook.HandbookError, 'exceeds 200'):
            handbook.collect(self.root)

    def test_project_include_rejected(self):
        self.code = '#include "other.cpp"\n' + self.code
        self.write()
        with self.assertRaisesRegex(handbook.HandbookError, 'standard library includes'):
            handbook.collect(self.root)

    def test_fullwidth_punctuation_rejected(self):
        self.code += '// 标点' + chr(0xff0c) + '\n'
        self.write()
        with self.assertRaisesRegex(handbook.HandbookError, 'halfwidth'):
            handbook.collect(self.root)

    def test_unknown_prerequisite_rejected(self):
        self.meta['prerequisites'] = ['missing']
        self.write()
        with self.assertRaisesRegex(handbook.HandbookError, 'unknown prerequisite'):
            handbook.collect(self.root)

    def test_prerequisite_cycle_rejected(self):
        self.meta['prerequisites'] = [self.meta['id']]
        self.write()
        with self.assertRaisesRegex(handbook.HandbookError, 'cycle'):
            handbook.collect(self.root)

    def test_curriculum_cannot_omit_demo(self):
        extra = dict(self.meta, id='basic.01_values.extra')
        (self.path.parent / 'extra.cpp').write_text(
            '/* demo-meta\n' + json.dumps(extra) + '\n*/\n' + self.code)
        with self.assertRaisesRegex(handbook.HandbookError, 'unlisted'):
            handbook.validate_curriculum(handbook.collect(self.root), self.root)

    def test_missing_required_demo_rejected(self):
        self.curriculum['sections'][0]['demos'].append('basic.01_values.missing')
        self.write_curriculum()
        with self.assertRaisesRegex(handbook.HandbookError, 'missing'):
            handbook.validate_curriculum(handbook.collect(self.root), self.root)

    def test_printing_rejected(self):
        self.code += 'void output() { std::cout << 3; }\n'
        self.write()
        with self.assertRaisesRegex(handbook.HandbookError, 'assertions and self-contained'):
            handbook.collect(self.root)

    def test_index_is_deterministic(self):
        demos = handbook.collect(self.root)
        sections = handbook.validate_curriculum(demos, self.root)
        first = handbook.generated(demos, sections)
        second = handbook.generated(handbook.collect(self.root), sections)
        self.assertEqual(first, second)

    def args(self, **kwargs):
        return argparse.Namespace(compiler='g++', section=None, id=None, sanitize=False, **kwargs)

    def test_empty_selection_fails(self):
        args = self.args()
        args.id = 'missing'
        with self.assertRaisesRegex(handbook.HandbookError, 'no demos match'):
            handbook.run_demos(handbook.collect(self.root), args, self.root)

    @unittest.skipUnless(shutil.which('g++'), 'GCC unavailable')
    def test_compiler_enforces_declared_standard(self):
        self.code = '#include <cassert>\nint main() { auto value = 3; assert(value == 3); }\n'
        self.write()
        with self.assertRaisesRegex(handbook.HandbookError, 'compile failed'):
            handbook.run_demos(handbook.collect(self.root), self.args(), self.root)

    @unittest.skipUnless(shutil.which('g++'), 'GCC unavailable')
    def test_runner_detects_failed_assertion(self):
        self.code = '#include <cassert>\nint main() { assert(false); }\n'
        self.write()
        with self.assertRaisesRegex(handbook.HandbookError, 'run failed'):
            handbook.run_demos(handbook.collect(self.root), self.args(), self.root)

    def test_advanced_standard_directory(self):
        self.path.unlink()
        self.path = self.root / 'advanced' / 'cpp14' / 'templates' / 'value.cpp'
        self.path.parent.mkdir(parents=True)
        self.meta.update(id='advanced.templates.value', section='templates', standard='c++14')
        self.write()
        demos = handbook.collect(self.root)
        self.assertEqual(demos[0]['standard'], 'c++14')


if __name__ == '__main__':
    unittest.main()
