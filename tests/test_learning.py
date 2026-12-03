from contextlib import redirect_stdout
from datetime import datetime
from io import StringIO
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest

from tools import handbook, learning


class LearningTests(unittest.TestCase):
    def setUp(self):
        output = handbook.ROOT / 'codex-output/tests'
        output.mkdir(parents=True, exist_ok=True)
        temporary = tempfile.TemporaryDirectory(dir=output)
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name)
        self.demo = dict(id='basic.values.value', title='变量', standard='c++98',
                         section='values', kind='language', tags=['value'],
                         knowledge_points=['初始化'], prerequisites=[],
                         references=['https://en.cppreference.com/w/cpp/language/initialization.html'])
        self.path = self.root / 'basic/values/value.cpp'
        self.path.parent.mkdir(parents=True)
        self.path.write_text('/* demo-meta\n' + json.dumps(self.demo) + '\n*/\n'
                             '#include <cassert>\nint main() { assert(1 == 1); }\n')
        (self.root / 'curriculum.json').write_text(json.dumps({'version': 1, 'sections': [
            dict(id='values', title='变量', summary='初始化.', track='core', demos=[self.demo['id']])]}))
        self.now = datetime(2026, 12, 3, 9, 5)

    def learn(self, *targets):
        with redirect_stdout(StringIO()):
            learning.learn(targets or ['value'], self.root, self.now)

    def table(self):
        return (self.root / 'LEARNING.md').read_text()

    def test_confirmation_records_time_without_year_and_source_stays_unchanged(self):
        original = self.path.read_bytes()
        self.learn()
        record = learning.read_records(self.root)[self.demo['id']]
        self.assertEqual(record['learned_at'], '12-03 09:05')
        self.assertIn('\u2705', self.table())
        self.assertIn('](basic/values/value.cpp)', self.table())
        self.assertNotIn('2026', self.table())
        self.assertEqual(original, self.path.read_bytes())

    def test_edit_invalidates_mark_and_review_restores_it(self):
        self.learn()
        old = learning.read_records(self.root)
        self.path.write_text(self.path.read_text() + '// changed\n')
        learning.refresh(root=self.root)
        self.assertIn('\U0001f504', self.table())
        self.assertNotIn('value.cpp) \u2705', self.table())
        self.assertEqual(old, learning.read_records(self.root))
        self.now = datetime(2027, 1, 2, 10, 30)
        self.learn()
        self.assertIn('\u2705', self.table())
        self.assertIn('01-02 10:30', self.table())

    def test_index_and_check_refresh_changed_progress(self):
        self.learn()
        self.path.write_text(self.path.read_text() + '// modified\n')
        with redirect_stdout(StringIO()):
            handbook.index_or_check('index', self.root)
            handbook.index_or_check('check', self.root)
        self.assertIn('\U0001f504', self.table())

    def test_unlearned_progress_has_no_confirmation_side_effect(self):
        learning.refresh(root=self.root)
        self.assertIn('\u2b1c', self.table())
        self.assertFalse((learning.directory(self.root) / 'progress.json').exists())

    def test_tree_lists_basic_before_advanced_and_every_demo_once(self):
        basic = dict(self.demo, path='basic/values/value.cpp')
        advanced = dict(basic, id='advanced.lambdas.capture',
                        path='advanced/cpp11/lambdas/capture.cpp')
        table = learning.render([advanced, basic], {}, self.root)
        self.assertIn('- basic/\n  - values/\n    - [value.cpp]', table)
        self.assertIn('- advanced/\n  - cpp11/\n    - lambdas/\n      - [capture.cpp]', table)
        self.assertNotIn('|', table)
        self.assertLess(table.index('[value.cpp]'), table.index('[capture.cpp]'))
        self.assertEqual(table.count('[value.cpp]'), 1)
        self.assertEqual(table.count('[capture.cpp]'), 1)

    def test_learning_immediately_updates_matching_table_row(self):
        learning.refresh(root=self.root)
        self.assertIn('\u2b1c', self.table())
        self.learn()
        row = next(line for line in self.table().splitlines() if '[value.cpp]' in line)
        self.assertTrue(row.startswith('    - [value.cpp]'))
        self.assertIn('\u2705 12-03 09:05', row)
        self.assertNotIn('value.cpp) \u2b1c', self.table())

    def test_directory_is_shown_once_for_multiple_demos(self):
        demo = dict(self.demo, path='basic/values/value.cpp')
        second = dict(demo, id='basic.values.other', path='basic/values/other.cpp')
        tree = learning.render([demo, second], {}, self.root)
        self.assertEqual(tree.count('- basic/'), 1)
        self.assertEqual(tree.count('  - values/'), 1)
        self.assertIn('    - [other.cpp]', tree)

    def test_refresh_migrates_legacy_view_and_keeps_records(self):
        self.learn()
        before = learning.read_records(self.root)
        legacy = learning.directory(self.root) / 'README.md'
        legacy.write_text('# 学习进度\nold view\n')
        learning.refresh(root=self.root)
        self.assertFalse(legacy.exists())
        self.assertEqual(before, learning.read_records(self.root))
        self.assertIn('\u2705', self.table())

    def test_selection_by_id_path_filename_and_absolute_path(self):
        demos = handbook.collect(self.root)
        for target in (self.demo['id'], 'basic/values/value.cpp', 'value.cpp', 'value', str(self.path)):
            self.assertEqual(learning.resolve(target, demos, self.root)['id'], self.demo['id'])

    def test_ambiguous_selection_and_unknown_batch_do_not_write(self):
        demos = handbook.collect(self.root)
        with self.assertRaisesRegex(handbook.HandbookError, 'candidates'):
            learning.resolve('value', demos + [dict(demos[0], id='other')], self.root)
        with self.assertRaises(handbook.HandbookError):
            self.learn('value', 'missing')
        self.assertFalse((learning.directory(self.root) / 'progress.json').exists())

    def test_stable_id_preserves_record_after_move(self):
        self.learn()
        moved = self.root / 'basic/other/value.cpp'
        moved.parent.mkdir()
        self.path.rename(moved)
        demo = dict(self.demo, path='basic/other/value.cpp')
        rendered = learning.render([demo], learning.read_records(self.root), self.root)
        self.assertIn('\u2705', rendered)

    def test_corrupt_records_are_preserved(self):
        path = learning.directory(self.root) / 'progress.json'
        path.parent.mkdir(parents=True)
        for content in ('{broken', '[]', '{"version": 1, "demos": {"id": null}}'):
            path.write_text(content)
            with self.assertRaises(handbook.HandbookError):
                self.learn()
            self.assertEqual(path.read_text(), content)

    def test_cli_confirmation_and_handbook_refresh(self):
        tools = self.root / 'tools'
        tools.mkdir()
        for name in ('learning.py', 'handbook.py'):
            shutil.copyfile(handbook.ROOT / 'tools' / name, tools / name)
        def run(script, *args):
            return subprocess.run([sys.executable, str(tools / script), *args],
                                  cwd=self.root, capture_output=True, text=True,
                                  env=dict(os.environ, PYTHONDONTWRITEBYTECODE='1'), timeout=10)
        marked = run('learning.py', 'learn', 'value.cpp', self.demo['id'])
        self.assertEqual(marked.returncode, 0, marked.stderr)
        self.assertEqual(len(learning.read_records(self.root)), 1)
        self.path.write_text(self.path.read_text() + '// changed via CLI test\n')
        indexed = run('handbook.py', 'index')
        self.assertEqual(indexed.returncode, 0, indexed.stderr)
        self.assertIn('\U0001f504', self.table())
        path = learning.directory(self.root) / 'progress.json'
        path.write_text('{broken')
        checked = run('handbook.py', 'check')
        self.assertEqual(checked.returncode, 1)
        self.assertIn('ERROR:', checked.stderr)
        self.assertNotIn('Traceback', checked.stderr)


if __name__ == '__main__':
    unittest.main()
