#!/usr/bin/env python3
"""Sync README checkboxes and render the learning tree."""
import argparse
from collections import defaultdict
from datetime import datetime
import json
import os
from pathlib import Path
import re
import sys
import tempfile

if __package__:
    from . import handbook
else:
    import handbook


COLUMN = '已学习'


def directory(root):
    return root / 'codex-output' / 'learning'


def read_records(root):
    path = directory(root) / 'progress.json'
    if not path.exists():
        view = root / 'LEARNING.md'
        records = {}
        if view.exists():
            pattern = r'^\s*- \[[^\]]+\]\(([^)]+)\) [✅🔄] (\d{2}-\d{2} \d{2}:\d{2})$'
            for match in re.finditer(pattern, view.read_text(encoding='utf-8'), re.M):
                parts = Path(match[1]).parts
                if len(parts) in (3, 4) and parts[0] in ('basic', 'advanced'):
                    ident = f'{parts[0]}.{parts[-2]}.{Path(parts[-1]).stem}'
                    records[ident] = {'learned': True, 'learned_at': match[2]}
        return records
    data = handbook.read_json(path)
    if not isinstance(data, dict) or data.get('version') not in (1, 2) or not isinstance(data.get('demos'), dict):
        raise handbook.HandbookError('invalid learning progress format')
    records = {}
    for ident, record in data['demos'].items():
        if not isinstance(record, dict):
            raise handbook.HandbookError(f'invalid learning record: {ident}')
        timestamp = record.get('learned_at', '')
        if not isinstance(timestamp, str) or (timestamp and not re.fullmatch(r'\d{2}-\d{2} \d{2}:\d{2}', timestamp)):
            raise handbook.HandbookError(f'invalid learning time: {ident}')
        if data['version'] == 1:
            if not isinstance(record.get('sha256'), str) or not re.fullmatch(r'[a-f0-9]{64}', record['sha256']) or not timestamp:
                raise handbook.HandbookError(f'invalid learning record: {ident}')
            learned = True
        else:
            learned = record.get('learned')
            if not isinstance(learned, bool):
                raise handbook.HandbookError(f'invalid learning state: {ident}')
        records[ident] = {'learned': learned, 'learned_at': timestamp}
    return records


def atomic_write(path, content):
    if path.exists() and path.read_text(encoding='utf-8') == content:
        return
    path.parent.mkdir(parents=True, exist_ok=True)
    temporary = None
    try:
        with tempfile.NamedTemporaryFile(mode='w', encoding='utf-8', dir=path.parent,
                                         delete=False) as stream:
            temporary = Path(stream.name)
            stream.write(content)
        os.replace(temporary, path)
    finally:
        if temporary is not None:
            temporary.unlink(missing_ok=True)


def read_statuses(demos, root):
    """README marks win; cached stable IDs carry timestamps and moved rows."""
    records = read_records(root)
    by_path = {demo['path']: demo['id'] for demo in demos}
    marks = {}
    readmes = sorted({root / Path(demo['path']).parent / 'README.md' for demo in demos})
    for readme in readmes:
        if not readme.exists():
            continue
        column = None
        for line in readme.read_text(encoding='utf-8').splitlines():
            if not line.lstrip().startswith('|'):
                continue
            cells = [part.strip() for part in line.strip().strip('|').split('|')]
            if cells[0] == 'Demo':
                column = cells.index(COLUMN) if COLUMN in cells else None
                continue
            link = re.match(r'\[[^\]]+\.cpp\]\(([^)]+)\)', cells[0])
            if column is None or not link:
                continue
            try:
                path = Path(os.path.normpath((readme.parent / link[1]).relative_to(root))).as_posix()
            except ValueError as error:
                raise handbook.HandbookError(f'{readme}: demo link must be inside the handbook') from error
            ident = by_path.get(path)
            if ident is None:
                continue
            if ident in marks:
                raise handbook.HandbookError(f'{readme}: duplicate learning row for {ident}')
            if column >= len(cells) or not re.fullmatch(r'\[(?: |x|X)\]', cells[column]):
                raise handbook.HandbookError(f'{readme}: {ident}: learning mark must be [ ] or [x]')
            marks[ident] = cells[column].lower() == '[x]'
    return {demo['id']: {'learned': marks.get(demo['id'], records.get(demo['id'], {}).get('learned', False)),
                         'learned_at': records.get(demo['id'], {}).get('learned_at', '')}
            for demo in demos}


def resolve(target, demos, root):
    path = Path(target)
    absolute = path.resolve() if path.is_absolute() else (root / path).resolve()
    matches = [demo for demo in demos if target in (demo['id'], demo['path'],
               Path(demo['path']).name, Path(demo['path']).stem)
               or absolute == (root / demo['path']).resolve()]
    if len(matches) != 1:
        choices = ', '.join(demo['path'] for demo in matches)
        raise handbook.HandbookError(f'demo selection must match exactly one: {target}'
                                     + (f'; candidates: {choices}' if choices else ''))
    return matches[0]


def render(demos, records, root):
    counts = defaultdict(lambda: [0, 0])
    for demo in demos:
        learned = records.get(demo['id'], {}).get('learned', False)
        folders = Path(demo['path']).parts[:-1]
        for depth in range(1, len(folders) + 1):
            counts[folders[:depth]][0 if learned else 1] += 1
    learned = sum(records.get(demo['id'], {}).get('learned', False) for demo in demos)
    lines = ['# 学习进度', '', f'已学习 {learned} / {len(demos)}, 未学习 {len(demos) - learned}.', '',
             '目录计数: 已学习/未学习. 时间使用本机时区, 格式为 MM-DD HH:MM.', '',
             '\u2705 已学习, \u2b1c 未学习.', '']
    previous = ()
    for demo in sorted(demos, key=lambda demo: (demo['path'].startswith('advanced/'), demo['path'])):
        record = records.get(demo['id'], {})
        learned = record.get('learned', False)
        folders = Path(demo['path']).parts[:-1]
        for depth, folder in enumerate(folders):
            prefix = folders[:depth + 1]
            if prefix != previous[:depth + 1]:
                done, remaining = counts[prefix]
                lines.append('  ' * depth + f'- {folder}/ (demo {done + remaining}, {done}/{remaining})')
        suffix = f' {record["learned_at"]}' if learned and record.get('learned_at') else ''
        state = '\u2705' if learned else '\u2b1c'
        lines.append('  ' * len(folders) + f'- {handbook.demo_link(demo, ".")} {state}{suffix}')
        previous = folders
    return '\n'.join(lines) + '\n'


def refresh(demos=None, root=handbook.ROOT, now=None, reset_targets=()):
    demos = handbook.collect(root) if demos is None else demos
    selected = [resolve(target, demos, root) for target in reset_targets]
    previous = read_records(root)
    records = read_statuses(demos, root)
    timestamp = (now or datetime.now().astimezone()).strftime('%m-%d %H:%M')
    for ident, record in records.items():
        if record['learned'] and (not previous.get(ident, {}).get('learned') or not record['learned_at']):
            record['learned_at'] = timestamp
    for demo in selected:
        records[demo['id']]['learned'] = False
    sections = handbook.validate_curriculum(demos, root)
    advanced = handbook.validate_curriculum(demos, root, 'advanced')
    outputs = handbook.generated(demos, sections, advanced, records)
    # Validate and prepare everything before replacing any user-edited checkbox.
    for name, content in outputs.items():
        if name.endswith('/README.md'):
            atomic_write(root / name, content)
    atomic_write(directory(root) / 'progress.json',
                 json.dumps({'version': 2, 'demos': records}, ensure_ascii=False, indent=2) + '\n')
    atomic_write(root / 'LEARNING.md', render(demos, records, root))
    legacy = directory(root) / 'README.md'
    if legacy.exists() and legacy.read_text(encoding='utf-8').startswith('# 学习进度\n'):
        legacy.unlink()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest='command', required=True)
    commands.add_parser('progress')
    commands.add_parser('reset').add_argument('demos', nargs='+', help='id, path or unique filename')
    args = parser.parse_args()
    try:
        refresh(reset_targets=args.demos if args.command == 'reset' else ())
        print(handbook.ROOT / 'LEARNING.md')
    except (handbook.HandbookError, OSError) as error:
        print(f'ERROR: {error}', file=sys.stderr)
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
