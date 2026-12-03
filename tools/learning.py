#!/usr/bin/env python3
"""Record learning confirmations and render local progress."""
import argparse
from datetime import datetime
import hashlib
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


def directory(root):
    return root / 'codex-output' / 'learning'


def read_records(root):
    path = directory(root) / 'progress.json'
    if not path.exists():
        return {}
    data = handbook.read_json(path)
    if not isinstance(data, dict) or data.get('version') != 1 or not isinstance(data.get('demos'), dict):
        raise handbook.HandbookError('invalid learning progress format')
    for ident, record in data['demos'].items():
        if (not isinstance(record, dict)
                or not isinstance(record.get('sha256'), str)
                or not re.fullmatch(r'[a-f0-9]{64}', record['sha256'])
                or not isinstance(record.get('learned_at'), str)
                or not re.fullmatch(r'\d{2}-\d{2} \d{2}:\d{2}', record['learned_at'])):
            raise handbook.HandbookError(f'invalid learning record: {ident}')
    return data['demos']


def atomic_write(path, content):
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


def fingerprint(demo, root):
    return hashlib.sha256((root / demo['path']).read_bytes()).hexdigest()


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
    lines = ['# 学习进度', '', '时间使用本机时区, 格式为 MM-DD HH:MM.', '',
             '\u2705 已学习, \u2b1c 未学习, \U0001f504 待复习.', '']
    learned = review = 0
    previous = ()
    for demo in sorted(demos, key=lambda demo: (demo['path'].startswith('advanced/'), demo['path'])):
        record = records.get(demo['id'])
        if record is None:
            state, timestamp = '\u2b1c', ''
        elif record['sha256'] == fingerprint(demo, root):
            state, timestamp = '\u2705', record['learned_at']
            learned += 1
        else:
            state, timestamp = '\U0001f504', record['learned_at']
            review += 1
        folders = Path(demo['path']).parts[:-1]
        for depth, folder in enumerate(folders):
            if folders[:depth + 1] != previous[:depth + 1]:
                lines.append('  ' * depth + f'- {folder}/')
        link = handbook.demo_link(demo, '.')
        suffix = f' {timestamp}' if timestamp else ''
        lines.append('  ' * len(folders) + f'- {link} {state}{suffix}')
        previous = folders
    lines[2:2] = [f'已学习 {learned} / {len(demos)}, 待复习 {review}.', '']
    return '\n'.join(lines) + '\n'


def refresh(demos=None, root=handbook.ROOT, existing_only=False):
    if existing_only and not ((directory(root) / 'progress.json').exists()
                              or (root / 'LEARNING.md').exists()):
        return
    demos = handbook.collect(root) if demos is None else demos
    records = read_records(root)
    atomic_write(root / 'LEARNING.md', render(demos, records, root))
    legacy = directory(root) / 'README.md'
    if legacy.exists() and legacy.read_text(encoding='utf-8').startswith('# 学习进度\n'):
        legacy.unlink()


def learn(targets, root=handbook.ROOT, now=None):
    demos = handbook.collect(root)
    selected = [resolve(target, demos, root) for target in targets]
    records = read_records(root)
    timestamp = (now or datetime.now().astimezone()).strftime('%m-%d %H:%M')
    for demo in selected:
        records[demo['id']] = {'sha256': fingerprint(demo, root), 'learned_at': timestamp}
    content = json.dumps({'version': 1, 'demos': records}, ensure_ascii=False, indent=2) + '\n'
    atomic_write(directory(root) / 'progress.json', content)
    refresh(demos, root)
    for demo in selected:
        print(f'已学习: {demo["path"]} ({timestamp})')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest='command', required=True)
    commands.add_parser('learn').add_argument('demos', nargs='+', help='id, path or unique filename')
    commands.add_parser('progress')
    args = parser.parse_args()
    try:
        if args.command == 'learn':
            learn(args.demos)
        else:
            refresh()
        print(handbook.ROOT / 'LEARNING.md')
    except (handbook.HandbookError, OSError) as error:
        print(f'ERROR: {error}', file=sys.stderr)
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
