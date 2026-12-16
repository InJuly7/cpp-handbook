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
        output = Path(__file__).resolve().parents[1] / 'codex-output' / 'tests'
        output.mkdir(parents=True, exist_ok=True)
        self.directory = tempfile.TemporaryDirectory(dir=output)
        self.addCleanup(self.directory.cleanup)
        self.root = Path(self.directory.name)
        self.path = self.root / 'basic' / '01_values' / 'value.cpp'
        self.path.parent.mkdir(parents=True)
        self.meta = dict(id='basic.01_values.value', learned=False, title='变量', standard='c++98',
                         section='01_values', kind='language', tags=['value'],
                         knowledge_points=['变量初始化', '断言验证结果'], prerequisites=[],
                         references=['https://en.cppreference.com/w/cpp/language/initialization.html'])
        self.code = '#include <cassert>\nint main() { int value = 3; assert(value == 3); }\n'
        self.write()
        self.curriculum = {'version': 1, 'sections': [
            dict(id='01_values', title='变量', summary='认识变量的初始化与赋值.',
                 track='core', demos=[self.meta['id']])]}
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

    def test_learning_metadata_requires_boolean(self):
        for value in (0, 1, 'true', None):
            with self.subTest(value=value):
                self.meta['learned'] = value
                self.write()
                with self.assertRaisesRegex(handbook.HandbookError, 'learned must be true or false'):
                    handbook.collect(self.root)

    def test_learning_metadata_is_required(self):
        del self.meta['learned']
        self.write()
        with self.assertRaisesRegex(handbook.HandbookError, 'metadata fields'):
            handbook.collect(self.root)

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

    def test_basic_line_limit_counts_metadata_and_blanks(self):
        line_count = len(self.path.read_text(encoding='utf-8').splitlines())
        self.code += '\n' * (200 - line_count)
        self.write()
        self.assertEqual(handbook.load_demo(self.path, self.root)['lines'], 200)

        self.code += '\n'
        self.write()
        with self.assertRaisesRegex(handbook.HandbookError, 'exceeds 200'):
            handbook.load_demo(self.path, self.root)

    def test_cpp11_demo_can_exceed_200_lines(self):
        self.path = self.root / 'advanced' / 'cpp11' / '01_values' / 'value.cpp'
        self.path.parent.mkdir(parents=True)
        self.meta.update(id='advanced.01_values.value', standard='c++11')
        self.code += '\n' * 201
        self.write()
        self.assertGreater(handbook.load_demo(self.path, self.root)['lines'], 200)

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

    def test_each_section_has_readme_with_knowledge_and_cpp_links(self):
        extra = dict(self.meta, id='basic.02_functions.other', section='02_functions',
                     title='函数', knowledge_points=['返回计算结果'], prerequisites=[self.meta['id']])
        other = self.root / 'basic' / '02_functions' / 'other.cpp'
        other.parent.mkdir()
        other.write_text('/* demo-meta\n' + json.dumps(extra) + '\n*/\n' + self.code)
        self.curriculum['sections'].append(dict(id='02_functions', title='函数',
            summary='学习函数调用.', track='core', demos=[extra['id']]))
        self.write_curriculum()
        with redirect_stdout(StringIO()):
            handbook.index_or_check('index', self.root)
        root_readme = (self.root / 'basic/README.md').read_text()
        self.assertIn('02_functions/README.md', root_readme)
        self.assertIn('学习函数调用.', root_readme)
        chapter = (other.parent / 'README.md').read_text()
        self.assertIn('[other.cpp](other.cpp)', chapter)
        self.assertIn('返回计算结果', chapter)
        self.assertIn('[value.cpp](../01_values/value.cpp)', chapter)
        self.assertIn('[基础导览](../README.md)', chapter)

    def test_missing_topic_readme_fails_check(self):
        with redirect_stdout(StringIO()):
            handbook.index_or_check('index', self.root)
        (self.path.parent / 'README.md').unlink()
        with self.assertRaisesRegex(handbook.HandbookError, '01_values/README.md: stale or missing'):
            handbook.index_or_check('check', self.root)

    def test_stale_topic_readme_fails_check(self):
        with redirect_stdout(StringIO()):
            handbook.index_or_check('index', self.root)
        (self.path.parent / 'README.md').write_text('# Outdated\n')
        with self.assertRaisesRegex(handbook.HandbookError, '01_values/README.md: stale or missing'):
            handbook.index_or_check('check', self.root)

    def test_knowledge_points_are_required(self):
        self.meta['knowledge_points'] = []
        self.write()
        with self.assertRaisesRegex(handbook.HandbookError, 'knowledge_points'):
            handbook.collect(self.root)

    def test_summary_is_required(self):
        self.curriculum['sections'][0]['summary'] = ''
        self.write_curriculum()
        with self.assertRaisesRegex(handbook.HandbookError, 'invalid or duplicate section'):
            handbook.validate_curriculum(handbook.collect(self.root), self.root)

    def test_numbered_cpp_filename_rejected(self):
        self.path = self.path.rename(self.path.with_name('01_value.cpp'))
        self.meta['id'] = 'basic.01_values.01_value'
        self.write()
        with self.assertRaisesRegex(handbook.HandbookError, 'number prefix'):
            handbook.collect(self.root)

    def test_markdown_operators_preserve_table_structure(self):
        self.meta['knowledge_points'] = ['a | b', 'x < y && y > z']
        self.write()
        demos = handbook.collect(self.root)
        sections = handbook.validate_curriculum(demos, self.root)
        readme = handbook.generated(demos, sections)['basic/01_values/README.md']
        self.assertIn('a &#124; b', readme)
        self.assertIn('x &lt; y &amp;&amp; y &gt; z', readme)

    def test_reference_cpp_tree_is_outside_demo_collection(self):
        reference = self.root / 'reference' / 'library.cpp'
        reference.parent.mkdir()
        reference.write_text('int unrelated;\n')
        self.assertEqual(len(handbook.collect(self.root)), 1)

    def test_advanced_readmes_cover_standard_and_topic_directories(self):
        extra = dict(self.meta, id='advanced.templates.sample', section='templates',
                     standard='c++17', prerequisites=[self.meta['id']])
        path = self.root / 'advanced/cpp17/templates/sample.cpp'
        path.parent.mkdir(parents=True)
        path.write_text('/* demo-meta\n' + json.dumps(extra) + '\n*/\n' + self.code)
        curriculum = {'version': 1, 'sections': [dict(id='templates', title='模板',
            summary='模板编译期计算.', standard='c++17', track='core', demos=[extra['id']])]}
        (self.root / 'advanced/curriculum.json').write_text(json.dumps(curriculum))
        with redirect_stdout(StringIO()):
            handbook.index_or_check('index', self.root)
            handbook.index_or_check('check', self.root)
        for name in ('advanced/README.md', 'advanced/cpp17/README.md',
                     'advanced/cpp17/templates/README.md'):
            self.assertTrue((self.root / name).is_file())
        chapter = (path.parent / 'README.md').read_text()
        self.assertIn('../../../basic/01_values/value.cpp', chapter)
        (path.parent / 'README.md').unlink()
        with self.assertRaisesRegex(handbook.HandbookError, 'stale or missing'):
            handbook.index_or_check('check', self.root)

    def test_cpp11_guide_places_cross_topic_prerequisites_first(self):
        basic = dict(self.meta, path='basic/01_values/value.cpp')
        assertion = dict(id='advanced.constants.static_assert', section='constants', path=(
            'advanced/cpp11/constants/static_assert.cpp'), title='编译期断言',
            standard='c++11', prerequisites=[basic['id']])
        deduction = dict(id='advanced.types.auto_deduction', section='types', path=(
            'advanced/cpp11/types/auto_deduction.cpp'), title='类型推导',
            standard='c++11', prerequisites=[assertion['id']])
        sections = [
            dict(id='types', title='类型', summary='学习类型.', standard='c++11',
                 demos=[deduction['id']]),
            dict(id='constants', title='常量', summary='学习常量.', standard='c++11',
                 demos=[assertion['id']]),
        ]
        for demo in (assertion, deduction):
            demo['knowledge_points'] = ['规则']
        guide = handbook.generated([basic, deduction, assertion], [], sections)[
            'advanced/cpp11/README.md']
        self.assertIn('1. [static_assert.cpp](constants/static_assert.cpp)', guide)
        self.assertIn('2. [auto_deduction.cpp](types/auto_deduction.cpp)', guide)
        self.assertNotIn('[value.cpp]', guide)

    def test_guides_keep_earlier_standards_in_topic_links_only(self):
        factory = dict(self.meta, id='advanced.library.make_unique', section='library',
                       standard='c++14', path='advanced/cpp14/library/make_unique.cpp')
        capture = dict(self.meta, id='advanced.lambdas.move_capture', section='lambdas',
                       standard='c++14', path='advanced/cpp14/lambdas/move_capture.cpp',
                       prerequisites=[factory['id']])
        example = dict(self.meta, id='advanced.library.optional', section='library',
                       standard='c++17', path='advanced/cpp17/library/optional.cpp',
                       prerequisites=[capture['id']])
        demos = [capture, factory, example]
        sections = [dict(id=d['section'], title=d['section'], summary='示例.',
                         standard=d['standard'], demos=[d['id']]) for d in demos]
        outputs = handbook.generated(demos, [], sections)
        guide14 = outputs['advanced/cpp14/README.md']
        guide17 = outputs['advanced/cpp17/README.md']
        self.assertIn('1. [make_unique.cpp](library/make_unique.cpp)', guide14)
        self.assertIn('2. [move_capture.cpp](lambdas/move_capture.cpp)', guide14)
        self.assertIn('1. [optional.cpp](library/optional.cpp)', guide17)
        self.assertNotIn('[move_capture.cpp]', guide17)
        topic = outputs['advanced/cpp17/library/README.md']
        self.assertIn('../../cpp14/lambdas/move_capture.cpp', topic)
        self.assertIn('[C++17 学习顺序](../README.md#学习顺序)', topic)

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
