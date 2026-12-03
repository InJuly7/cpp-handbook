import json
from pathlib import Path
import tempfile
import unittest

from tools.scan_cpp_features import mask_noncode, scan


class SourceFeatureTests(unittest.TestCase):
    def setUp(self):
        output = Path(__file__).resolve().parents[1] / 'codex-output' / 'tests'
        output.mkdir(parents=True, exist_ok=True)
        self.directory = tempfile.TemporaryDirectory(dir=output)
        self.addCleanup(self.directory.cleanup)
        self.root = Path(self.directory.name)

    def source(self, name, code):
        path = self.root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(code)
        return path

    def test_all_source_extensions_are_read(self):
        for suffix in ('.cpp', '.cu', '.h', '.hpp', '.cuh', '.inl'):
            self.source('deep/nested/example' + suffix, 'constexpr int value = 3;\n')
        self.source('generated.h.in', '#pragma once\n#define VERSION @VERSION@\n')
        self.source('config.in', '#pragma once\n#define VALUE 3\n')
        self.source('ignored.md', 'constexpr int value = 3;')
        result = scan(self.root)
        self.assertEqual(result['source_files'], 8)
        self.assertEqual(result['features']['constexpr_function']['candidate_files'], 6)
        self.assertEqual(len({f['path'] for f in result['files']}), 8)

    def test_comments_and_literals_do_not_create_modern_features(self):
        self.source('notes.hpp', '''
// concept Named = true;
/* consteval int call(); */
const char* first = "std::span<int>";
const char* second = R"tag(std::bit_cast<int>(value); requires(int x) {})tag";
int value = 3;
''')
        result = scan(self.root)
        for key in ('concepts', 'consteval', 'span', 'bit_cast', 'requires_expression'):
            self.assertEqual(result['features'][key]['candidate_occurrences'], 0, key)

    def test_mask_preserves_offsets_and_newlines(self):
        text = 'int x; /* first\nsecond */\nconst char* t = "abc";\n'
        masked = mask_noncode(text)
        self.assertEqual(len(text), len(masked))
        self.assertEqual([i for i, c in enumerate(text) if c == '\n'],
                         [i for i, c in enumerate(masked) if c == '\n'])
        self.assertTrue(masked.startswith('int x;'))
        self.assertNotIn('abc', masked)

    def test_digital_separator_and_literal_operator_are_preserved(self):
        self.source('literal.cpp', '''
constexpr unsigned long long operator"" _unit(unsigned long long n) { return n; }
int value = 1'000;
''')
        result = scan(self.root)
        self.assertEqual(result['features']['user_literals']['candidate_files'], 1)
        self.assertEqual(result['features']['digit_separators']['candidate_files'], 1)

    def test_parameter_pack_is_not_a_fold_expression(self):
        self.source('forward.hpp', 'template<class... T> void call(T&&...) {}\n')
        result = scan(self.root)
        self.assertEqual(result['features']['fold_expression']['candidate_occurrences'], 0)
        self.source('fold.hpp', 'template<class... T> auto sum(T... v) { return (0 + ... + v); }\n')
        result = scan(self.root)
        self.assertEqual(result['features']['fold_expression']['candidate_files'], 1)

    def test_plain_declval_alias_is_not_expression_sfinae_evidence(self):
        self.source('alias.hpp', 'template<class T> using value_t = decltype(std::declval<T>().value());\n')
        result = scan(self.root)
        self.assertEqual(result['features']['expression_sfinae']['candidate_files'], 0)
        self.source('probe.hpp', 'template<class F, class = decltype(std::declval<F>()())> void probe();\n')
        result = scan(self.root)
        self.assertEqual(result['features']['expression_sfinae']['candidate_files'], 1)

    def test_snapshot_changes_when_any_source_changes(self):
        path = self.source('a.cpp', 'int value = 3;\n')
        before = scan(self.root)
        self.assertEqual(before, scan(self.root))
        path.write_text('int value = 4;\n')
        after = scan(self.root)
        self.assertNotEqual(before['files'][0]['sha256'], after['files'][0]['sha256'])
        self.assertEqual(after['source_bytes'], path.stat().st_size)

    def test_feature_evidence_has_actual_line_number(self):
        self.source('value.hpp', '// nullptr\n\nint* p = nullptr;\n')
        evidence = scan(self.root)['features']['nullptr']['evidence'][0]
        self.assertEqual(evidence['line'], 3)
        self.assertEqual(evidence['end_line'], 3)

    def test_demo_mapping_uses_generic_metadata_tags(self):
        self.source('value.hpp', 'int* p = nullptr;\n')
        index = self.root / 'index.json'
        index.write_text(json.dumps({'demos': [
            {'id': 'advanced.type_system.nullptr', 'path': 'advanced/cpp11/type_system/nullptr.cpp',
             'tags': ['nullptr']},
            {'id': 'basic.values.value', 'path': 'basic/values/value.cpp', 'tags': ['nullptr']}]}))
        result = scan(self.root, index)
        self.assertEqual(result['features']['nullptr']['demo_ids'], ['advanced.type_system.nullptr'])


if __name__ == '__main__':
    unittest.main()
