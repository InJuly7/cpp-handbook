from contextlib import redirect_stdout
from datetime import datetime
from io import StringIO
import json
import re
from itertools import product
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
        self.demo = dict(id='basic.values.value', learned=False, title='变量', standard='c++98',
                         section='values', kind='language', tags=['value'],
                         knowledge_points=['初始化'], prerequisites=[],
                         references=['https://en.cppreference.com/w/cpp/language/initialization.html'])
        self.path = self.root / 'basic/values/value.cpp'
        self.path.parent.mkdir(parents=True)
        self.write_demo(self.path, self.demo)
        self.curriculum = {'version': 1, 'sections': [
            dict(id='values', title='变量', summary='初始化.', track='core', demos=[self.demo['id']])]}
        self.write_curriculum()
        self.now = datetime(2026, 12, 3, 9, 5)

    def write_demo(self, path, meta):
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text('/* demo-meta\n' + json.dumps(meta) + '\n*/\n'
                        '#include <cassert>\nint main() { assert(1 == 1); }\n')

    def write_curriculum(self):
        (self.root / 'curriculum.json').write_text(json.dumps(self.curriculum))

    def refresh(self, **kwargs):
        learning.refresh(root=self.root, now=self.now, **kwargs)

    def mark(self, path=None, checked=True, text=None):
        path = path or self.path
        readme = path.parent / 'README.md'
        lines = readme.read_text().splitlines()
        for i, line in enumerate(lines):
            if line.startswith(f'| [{path.name}]'):
                cells = line.split('|')
                cells[-2] = ' ' + (text if text is not None else '[x]' if checked else '[ ]') + ' '
                lines[i] = '|'.join(cells)
                break
        else:
            self.fail(f'missing README row: {path}')
        readme.write_text('\n'.join(lines) + '\n')

    def set_cpp_mark(self, checked):
        source = self.path.read_text()
        self.path.write_text(re.sub(r'("learned"\s*:\s*)(true|false)',
                                   lambda match: match[1] + str(checked).lower(), source, count=1))

    def set_view_mark(self, checked):
        view = self.root / 'LEARNING.md'
        lines = view.read_text().splitlines()
        for number, line in enumerate(lines):
            if '[value.cpp]' in line:
                lines[number] = re.sub(r'(\.cpp\)) .*$', lambda match: match[1] + (' ✅' if checked else ' ⬜'), line)
        view.write_text('\n'.join(lines) + '\n')

    def assert_synced(self, learned):
        demo = handbook.load_demo(self.path, self.root)
        self.assertEqual(demo['learned'], learned)
        self.assertEqual(learning.read_readme_marks([demo], self.root)[demo['id']], learned)
        self.assertEqual(learning.read_view(self.root)[demo['path']]['learned'], learned)
        index = json.loads((self.root / 'index.json').read_text())
        self.assertEqual(next(row for row in index['demos'] if row['id'] == demo['id'])['learned'], learned)

    def table(self):
        return (self.root / 'LEARNING.md').read_text()

    def prepare_mark(self):
        self.refresh()
        self.mark()
        self.refresh()

    def add_second(self, advanced=False):
        if advanced:
            meta = dict(self.demo, id='advanced.lambdas.capture', section='lambdas', standard='c++11')
            path = self.root / 'advanced/cpp11/lambdas/capture.cpp'
            curriculum = {'version': 1, 'sections': [dict(id='lambdas', title='捕获', summary='捕获.',
                standard='c++11', track='core', demos=[meta['id']])]}
            path.parent.mkdir(parents=True)
            (self.root / 'advanced/curriculum.json').write_text(json.dumps(curriculum))
        else:
            meta = dict(self.demo, id='basic.values.other')
            path = self.path.with_name('other.cpp')
            self.curriculum['sections'][0]['demos'].append(meta['id'])
            self.write_curriculum()
        self.write_demo(path, meta)
        return path, meta

    def test_manual_mark_syncs_metadata_and_preserves_cpp_body(self):
        original = self.path.read_bytes()
        self.prepare_mark()
        record = learning.read_records(self.root)[self.demo['id']]
        self.assertEqual(record, {'learned': True, 'learned_at': '12-03 09:05'})
        self.assertIn('value.cpp) ✅ 12-03 09:05', self.table())
        self.assertNotIn('2026', self.table())
        self.assertEqual(original.split(b'*/', 1)[1], self.path.read_bytes().split(b'*/', 1)[1])
        self.assert_synced(True)

    def test_all_three_unchecked_override_cached_learned_state(self):
        self.prepare_mark()
        self.mark(checked=False)
        self.set_cpp_mark(False)
        self.set_view_mark(False)
        self.refresh()
        self.assertIn('value.cpp) ⬜', self.table())
        self.assertIn('已学习 0 / 1, 未学习 1.', self.table())
        self.assertFalse(learning.read_records(self.root)[self.demo['id']]['learned'])

    def test_cpp_edits_and_formatting_preserve_mark_and_timestamp(self):
        self.prepare_mark()
        self.path.write_text(self.path.read_text() + '// changed\n')
        self.now = datetime(2027, 1, 2, 10, 30)
        self.refresh()
        self.assertIn('value.cpp) ✅ 12-03 09:05', self.table())
        self.assertNotIn('待复习', self.table())

    def test_index_and_check_preserve_marks_and_leave_progress_unchanged(self):
        self.refresh()
        self.mark()
        before = self.table()
        cache = learning.directory(self.root) / 'progress.json'
        cached = cache.read_bytes()
        with redirect_stdout(StringIO()):
            handbook.index_or_check('index', self.root)
            with self.assertRaisesRegex(handbook.HandbookError, 'learning states differ'):
                handbook.index_or_check('check', self.root)
        self.assertIn('| [x] |', (self.path.parent / 'README.md').read_text())
        self.assertEqual(before, self.table())
        self.assertEqual(cached, cache.read_bytes())
        self.refresh()
        self.assertIn('value.cpp) ✅', self.table())

    def test_check_reports_conflict_and_leaves_progress_creation_to_sync(self):
        with redirect_stdout(StringIO()):
            handbook.index_or_check('index', self.root)
        self.mark()
        with self.assertRaisesRegex(handbook.HandbookError, 'learning states differ'):
            handbook.index_or_check('check', self.root)
        self.assertFalse((self.root / 'LEARNING.md').exists())
        self.assertFalse((learning.directory(self.root) / 'progress.json').exists())
        self.refresh()
        self.assert_synced(True)
        with redirect_stdout(StringIO()):
            handbook.index_or_check('check', self.root)

    def test_batch_marks_sync_basic_and_advanced_folder_totals(self):
        basic, _ = self.add_second()
        advanced, _ = self.add_second(advanced=True)
        self.refresh()
        self.mark(basic)
        self.mark(advanced)
        self.refresh()
        tree = self.table()
        for line in ('<summary>basic/ (demo 2, 1/2)</summary>',
                     '<summary>values/ (demo 2, 1/2)</summary>',
                     '<summary>advanced/ (demo 1, 1/1)</summary>',
                     '<summary>cpp11/ (demo 1, 1/1)</summary>',
                     '<summary>lambdas/ (demo 1, 1/1)</summary>'):
            self.assertIn(line, tree)
        self.assertIn('已学习 2 / 3, 未学习 1.', tree)
        self.assertLess(tree.index('<summary>basic/'), tree.index('<summary>advanced/'))
        self.assertEqual(tree.count('[value.cpp]'), 1)
        self.assertEqual(tree.count('[capture.cpp]'), 1)
        folders = []
        for line in tree.splitlines():
            row = line.strip()
            if row == '- <details>':
                folders.append(None)
            elif row.startswith('<summary>'):
                folders[-1] = row.removeprefix('<summary>').split('/ (demo', 1)[0]
            elif row == '</details>':
                self.assertTrue(folders)
                folders.pop()
            elif link := re.match(r'- \[[^\]]+\]\(([^)]+\.cpp)\)', row):
                self.assertEqual(tuple(folders), Path(link[1]).parts[:-1])
        self.assertEqual(folders, [])
        self.assertEqual(tree.count('<details>'), 5)
        self.assertNotIn('<details open', tree)

    def test_explicit_code_reset_affects_only_selected_demos(self):
        second, _ = self.add_second()
        self.refresh()
        self.mark()
        self.mark(second)
        self.refresh()
        self.refresh(reset_targets=['value.cpp'])
        self.assertIn('value.cpp) ⬜', self.table())
        self.assertIn('other.cpp) ✅', self.table())
        readme = (self.path.parent / 'README.md').read_text()
        row = next(line for line in readme.splitlines() if line.startswith('| [value.cpp]'))
        self.assertTrue(row.endswith('| [ ] |'))
        self.refresh()
        self.assertIn('value.cpp) ⬜', self.table())

    def test_multiple_code_reset_and_recheck_gets_new_time(self):
        second, meta = self.add_second()
        self.refresh()
        self.mark()
        self.mark(second)
        self.refresh()
        self.refresh(reset_targets=['value.cpp', meta['id']])
        self.assertIn('已学习 0 / 2', self.table())
        self.mark()
        self.now = datetime(2027, 1, 2, 10, 30)
        self.refresh()
        self.assertIn('value.cpp) ✅ 01-02 10:30', self.table())

    def test_new_demo_defaults_unlearned_without_resetting_old_demo(self):
        self.prepare_mark()
        second, _ = self.add_second()
        self.refresh()
        self.assertIn('value.cpp) ✅', self.table())
        self.assertIn('other.cpp) ⬜', self.table())
        self.assertIn('| [ ] |', (second.parent / 'README.md').read_text())

    def test_old_fingerprint_record_migrates_even_after_content_changed(self):
        path = learning.directory(self.root) / 'progress.json'
        path.parent.mkdir(parents=True)
        path.write_text(json.dumps({'version': 1, 'demos': {self.demo['id']: {
            'sha256': '0' * 64, 'learned_at': '12-02 08:30'}}}))
        self.refresh()
        self.assertIn('value.cpp) ✅ 12-02 08:30', self.table())
        self.assertIn('| [x] |', (self.path.parent / 'README.md').read_text())
        data = json.loads(path.read_text())
        self.assertEqual(data['version'], 2)
        self.assertNotIn('sha256', data['demos'][self.demo['id']])

    def test_move_with_stable_id_keeps_cached_status(self):
        self.prepare_mark()
        moved = dict(handbook.collect(self.root)[0], path='basic/elsewhere/value.cpp')
        statuses = learning.read_statuses([moved], self.root)
        self.assertTrue(statuses[self.demo['id']]['learned'])

    def test_mark_survives_missing_local_cache(self):
        self.prepare_mark()
        (learning.directory(self.root) / 'progress.json').unlink()
        self.now = datetime(2027, 1, 2, 10, 30)
        self.refresh()
        self.assertIn('value.cpp) ✅ 12-03 09:05', self.table())

    def test_learned_cpp_and_view_win_over_unchecked_readme_without_cache(self):
        self.prepare_mark()
        (learning.directory(self.root) / 'progress.json').unlink()
        self.mark(checked=False)
        self.refresh()
        self.assert_synced(True)

    def test_uppercase_mark_is_synced(self):
        self.refresh()
        self.mark(text='[X]')
        self.refresh()
        self.assertIn('value.cpp) ✅', self.table())

    def test_repeated_refresh_is_idempotent(self):
        self.prepare_mark()
        files = [self.path, self.root / 'index.json', self.root / 'LEARNING.md', self.path.parent / 'README.md',
                 learning.directory(self.root) / 'progress.json']
        before = [(p.read_bytes(), p.stat().st_mtime_ns) for p in files]
        self.now = datetime(2027, 1, 2, 10, 30)
        self.refresh()
        self.assertEqual(before, [(p.read_bytes(), p.stat().st_mtime_ns) for p in files])

    def test_invalid_marks_fail_without_replacing_readme_or_records(self):
        self.prepare_mark()
        self.mark(text='oops')
        readme = self.path.parent / 'README.md'
        before = readme.read_bytes()
        records = (learning.directory(self.root) / 'progress.json').read_bytes()
        with self.assertRaisesRegex(handbook.HandbookError, 'learning mark'):
            self.refresh()
        self.assertEqual(before, readme.read_bytes())
        self.assertEqual(records, (learning.directory(self.root) / 'progress.json').read_bytes())

    def test_unknown_reset_batch_does_not_change_progress(self):
        self.prepare_mark()
        before = self.table()
        with self.assertRaises(handbook.HandbookError):
            self.refresh(reset_targets=['value', 'missing'])
        self.assertEqual(before, self.table())

    def test_duplicate_rows_fail_without_erasing_manual_marks(self):
        self.prepare_mark()
        readme = self.path.parent / 'README.md'
        text = readme.read_text()
        row = next(line for line in text.splitlines() if line.startswith('| [value.cpp]'))
        readme.write_text(text + row + '\n')
        with self.assertRaisesRegex(handbook.HandbookError, 'duplicate'):
            self.refresh()
        self.assertIn('| [x] |', readme.read_text())

    def test_multiple_same_filenames_resolve_by_path_or_id(self):
        demos = handbook.collect(self.root)
        for target in (self.demo['id'], 'basic/values/value.cpp', 'value.cpp', 'value', str(self.path)):
            self.assertEqual(learning.resolve(target, demos, self.root)['id'], self.demo['id'])
        with self.assertRaisesRegex(handbook.HandbookError, 'candidates'):
            learning.resolve('value', demos + [dict(demos[0], id='other')], self.root)

    def test_corrupt_cache_is_preserved(self):
        path = learning.directory(self.root) / 'progress.json'
        path.parent.mkdir(parents=True)
        for content in ('{broken', '[]', '{"version": 2, "demos": {"id": null}}'):
            path.write_text(content)
            with self.assertRaises(handbook.HandbookError):
                self.refresh()
            self.assertEqual(path.read_text(), content)

    def test_all_three_source_combinations_use_learned_wins(self):
        for cpp, readme, view in product((False, True), repeat=3):
            with self.subTest(cpp=cpp, readme=readme, view=view):
                self.refresh(reset_targets=['value'])
                self.set_cpp_mark(cpp)
                self.mark(checked=readme)
                self.set_view_mark(view)
                self.refresh()
                self.assert_synced(cpp or readme or view)

    def test_readme_and_view_learning_survive_cpp_uncheck(self):
        self.prepare_mark()
        self.set_cpp_mark(False)
        self.refresh()
        self.assert_synced(True)

    def test_explicit_reset_clears_all_three_sources_and_stays_clear(self):
        self.prepare_mark()
        self.refresh(reset_targets=['value'])
        self.assert_synced(False)
        self.refresh()
        self.assert_synced(False)

    def test_learning_view_edit_updates_cpp_and_readme(self):
        self.refresh()
        self.set_view_mark(True)
        self.refresh()
        self.assert_synced(True)

    def test_metadata_edit_updates_readme_and_learning_view(self):
        self.refresh()
        self.set_cpp_mark(True)
        self.refresh()
        self.assert_synced(True)

    def test_bad_view_is_reported_without_overwriting_cpp_or_readme(self):
        self.prepare_mark()
        view = self.root / 'LEARNING.md'
        view.write_text(view.read_text().replace('value.cpp) ✅', 'value.cpp) invalid'))
        files = [self.path, self.path.parent / 'README.md', view]
        before = [p.read_bytes() for p in files]
        with self.assertRaisesRegex(handbook.HandbookError, 'learning state'):
            self.refresh()
        self.assertEqual(before, [p.read_bytes() for p in files])

    def test_cli_progress_and_targeted_code_reset(self):
        self.prepare_mark()
        tools = self.root / 'tools'
        tools.mkdir()
        for name in ('learning.py', 'handbook.py'):
            shutil.copyfile(handbook.ROOT / 'tools' / name, tools / name)
        def run(script, *args):
            return subprocess.run([sys.executable, str(tools / script), *args],
                                  cwd=self.root, capture_output=True, text=True,
                                  env=dict(os.environ, PYTHONDONTWRITEBYTECODE='1'), timeout=10)
        self.assertEqual(run('learning.py', 'progress').returncode, 0)
        self.assertIn('value.cpp) ✅', self.table())
        reset = run('learning.py', 'reset', 'value.cpp')
        self.assertEqual(reset.returncode, 0, reset.stderr)
        self.assertIn('value.cpp) ⬜', self.table())
        path = learning.directory(self.root) / 'progress.json'
        path.write_text('{broken')
        checked = run('handbook.py', 'check')
        self.assertEqual(checked.returncode, 1)
        self.assertIn('ERROR:', checked.stderr)
        self.assertNotIn('Traceback', checked.stderr)


if __name__ == '__main__':
    unittest.main()
