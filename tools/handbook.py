#!/usr/bin/env python3
"""Generate demo indexes, validate metadata, compile and run independent demos."""
import argparse
import json
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import unicodedata

ROOT = Path(__file__).resolve().parents[1]
STANDARDS = ('c++98', 'c++03', 'c++11', 'c++14', 'c++17', 'c++20', 'c++23', 'c++26')
FIELDS = {'id', 'title', 'standard', 'section', 'kind', 'tags', 'prerequisites', 'references'}
META = re.compile(r'\A/\* demo-meta\s*(\{.*?\})\s*\*/', re.S)
REFERENCE = re.compile(r'https://en\.cppreference\.com/(?:w/)?cpp/[^?#]+(?:#[^ ]+)?\Z')


class HandbookError(Exception):
    pass


def read_json(path):
    try:
        return json.loads(path.read_text(encoding='utf-8'))
    except (OSError, ValueError) as error:
        raise HandbookError(f'{path}: {error}') from error


def load_demo(path, root=ROOT):
    relative = path.relative_to(root).as_posix()
    source = path.read_text(encoding='utf-8')
    match = META.match(source)
    if not match:
        raise HandbookError(f'{relative}: missing leading demo-meta JSON')
    try:
        meta = json.loads(match.group(1))
    except ValueError as error:
        raise HandbookError(f'{relative}: invalid metadata: {error}') from error
    if not isinstance(meta, dict) or set(meta) != FIELDS:
        raise HandbookError(f'{relative}: metadata fields must be {sorted(FIELDS)}')
    for key in ('id', 'title', 'standard', 'section', 'kind'):
        if not isinstance(meta[key], str) or not meta[key].strip():
            raise HandbookError(f'{relative}: {key} must be a nonempty string')
    for key in ('tags', 'prerequisites', 'references'):
        if not isinstance(meta[key], list) or any(not isinstance(v, str) or not v for v in meta[key]):
            raise HandbookError(f'{relative}: {key} must be a list of nonempty strings')
        if len(meta[key]) != len(set(meta[key])):
            raise HandbookError(f'{relative}: duplicate {key}')
    if not meta['tags'] or not meta['references']:
        raise HandbookError(f'{relative}: tags and references are required')
    if any(not REFERENCE.fullmatch(ref) for ref in meta['references']):
        raise HandbookError(f'{relative}: references must be specific cppreference pages')
    if meta['standard'] not in STANDARDS:
        raise HandbookError(f'{relative}: unsupported standard {meta["standard"]}')
    if meta['kind'] not in ('language', 'library', 'idiom'):
        raise HandbookError(f'{relative}: invalid kind')
    parts = Path(relative).parts
    if parts[0] == 'basic':
        valid_path = len(parts) == 3 and meta['standard'] in STANDARDS[:2]
    elif parts[0] == 'advanced':
        expected = meta['standard'].replace('c++', 'cpp')
        valid_path = len(parts) == 4 and parts[1] == expected and meta['standard'] in STANDARDS[2:]
    else:
        valid_path = False
    if not valid_path or parts[-2] != meta['section']:
        raise HandbookError(f'{relative}: directory does not match section/standard')
    expected_id = f'{parts[0]}.{meta["section"]}.{path.stem}'
    if meta['id'] != expected_id:
        raise HandbookError(f'{relative}: expected id {expected_id}')
    if not re.fullmatch(r'[a-z0-9_]+', meta['section']) or not re.fullmatch(r'[a-z0-9_]+', path.stem):
        raise HandbookError(f'{relative}: use lowercase path identifiers')
    lines = len(source.splitlines())
    if lines > 200:
        raise HandbookError(f'{relative}: {lines} lines exceeds 200')
    for number, line in enumerate(source.splitlines(), 1):
        if any(ord(c) > 127 and unicodedata.category(c)[0] in 'PSZ' for c in line):
            raise HandbookError(f'{relative}:{number}: use halfwidth punctuation and symbols')
    code = source[match.end():]
    # These checks catch common mistakes. Compilation and review remain required.
    for line in code.splitlines():
        if re.match(r'\s*#\s*include\b', line):
            if not re.fullmatch(r'\s*#\s*include\s*<[a-z0-9_]+>\s*', line):
                raise HandbookError(f'{relative}: only standard library includes are allowed')
    if not re.search(r'\bint\s+main\s*\(', code):
        raise HandbookError(f'{relative}: independent main is required')
    if not re.search(r'\b(?:assert|static_assert)\s*\(', code):
        raise HandbookError(f'{relative}: assertion is required')
    if re.search(r'\b(?:printf|puts|putchar|scanf|fopen|freopen|gets|fgets)\s*\(|\bstd::(?:cout|cerr|clog|cin|wcout|wcin|ifstream|ofstream|fstream)\b', code):
        raise HandbookError(f'{relative}: use assertions and self-contained data')
    if re.search(r'^\s*#\s*define\s+NDEBUG\b', code, re.M):
        raise HandbookError(f'{relative}: assertions must stay enabled')
    return dict(meta, path=relative, lines=lines)


def collect(root=ROOT):
    paths = sorted(p for p in root.rglob('*.cpp')
                   if not any(part in ('.git', 'build', '.venv') for part in p.relative_to(root).parts))
    if not paths:
        raise HandbookError('no CPP demos found')
    demos = [load_demo(path, root) for path in paths]
    ids = {demo['id'] for demo in demos}
    if len(ids) != len(demos):
        raise HandbookError('duplicate demo id')
    by_id = {demo['id']: demo for demo in demos}
    visiting, visited = set(), set()

    def visit(ident):
        if ident in visiting:
            raise HandbookError(f'prerequisite cycle at {ident}')
        if ident in visited:
            return
        visiting.add(ident)
        for pre in by_id[ident]['prerequisites']:
            if pre not in ids:
                raise HandbookError(f'{ident}: unknown prerequisite {pre}')
            visit(pre)
        visiting.remove(ident)
        visited.add(ident)

    for ident in ids:
        visit(ident)
    return demos


def validate_curriculum(demos, root=ROOT):
    curriculum = read_json(root / 'curriculum.json')
    if not isinstance(curriculum, dict) or curriculum.get('version') != 1:
        raise HandbookError('curriculum.json: expected version 1')
    sections = curriculum.get('sections')
    if not isinstance(sections, list) or not sections:
        raise HandbookError('curriculum.json: nonempty sections required')
    actual = {demo['id']: demo for demo in demos if demo['path'].startswith('basic/')}
    listed, section_ids = set(), set()
    for section in sections:
        if not isinstance(section, dict) or set(section) != {'id', 'title', 'track', 'demos'}:
            raise HandbookError('curriculum.json: invalid section fields')
        if (not isinstance(section['id'], str) or section['id'] in section_ids
                or not isinstance(section['title'], str) or not section['title']
                or section['track'] not in ('core', 'supplement')
                or not isinstance(section['demos'], list) or not section['demos']):
            raise HandbookError('curriculum.json: invalid or duplicate section')
        section_ids.add(section['id'])
        for ident in section['demos']:
            if not isinstance(ident, str) or ident not in actual or ident in listed:
                raise HandbookError(f'curriculum.json: missing or duplicate demo {ident}')
            if actual[ident]['section'] != section['id']:
                raise HandbookError(f'curriculum.json: wrong section for {ident}')
            listed.add(ident)
    if listed != set(actual):
        raise HandbookError(f'curriculum.json: unlisted basic demos {sorted(set(actual) - listed)}')
    return sections


def generated(demos, sections):
    by_id = {demo['id']: demo for demo in demos}
    lines = ['# 基础目录', '', '<!-- Generated by tools/handbook.py index. -->', '']
    for section in sections:
        lines += [f'## {section["id"]}. {section["title"]}', '',
                  '| 示例 | 标准 | 前置示例 |', '| --- | --- | --- |']
        for ident in section['demos']:
            demo = by_id[ident]
            prereqs = ', '.join(f'[{by_id[pre]["title"]}](../{by_id[pre]["path"]})'
                                for pre in demo['prerequisites']) or '-'
            lines.append(f'| [{demo["title"]}]({demo["path"][6:]}) | {demo["standard"]} | {prereqs} |')
        lines.append('')
    return {'index.json': json.dumps({'version': 1, 'demos': demos}, ensure_ascii=False, indent=2) + '\n',
            'basic/README.md': '\n'.join(lines)}


def index_or_check(mode, root=ROOT):
    demos = collect(root)
    sections = validate_curriculum(demos, root)
    for name, content in generated(demos, sections).items():
        path = root / name
        if mode == 'index':
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(content, encoding='utf-8')
        elif not path.exists() or path.read_text(encoding='utf-8') != content:
            raise HandbookError(f'{name}: stale or missing; run python3 tools/handbook.py index')
    print(f'{mode}: {len(demos)} demos, {len(sections)} basic sections OK')
    return demos


def run_demos(demos, args, root=ROOT):
    selected = [demo for demo in demos
                if (not args.section or demo['section'] == args.section)
                and (not args.id or demo['id'] == args.id)]
    if not selected:
        raise HandbookError('no demos match the requested selection')
    if not shutil.which(args.compiler):
        raise HandbookError(f'compiler unavailable: {args.compiler}')
    with tempfile.TemporaryDirectory(prefix='cpp-handbook-') as directory:
        for number, demo in enumerate(selected):
            executable = Path(directory) / f'demo-{number}'
            command = [args.compiler, '-std=' + demo['standard'], '-Wall', '-Wextra',
                       '-Werror', '-pedantic-errors', '-UNDEBUG']
            if args.sanitize:
                command += ['-fsanitize=address,undefined', '-fno-omit-frame-pointer', '-g']
            command += [str(root / demo['path']), '-o', str(executable)]
            try:
                compiled = subprocess.run(command, capture_output=True, text=True, timeout=60)
                if compiled.returncode:
                    raise HandbookError(f'{demo["path"]}: compile failed\n{compiled.stdout}{compiled.stderr}')
                ran = subprocess.run([str(executable)], cwd=directory, capture_output=True,
                                     text=True, timeout=10)
                if ran.returncode or ran.stdout or ran.stderr:
                    raise HandbookError(f'{demo["path"]}: run failed or produced output '
                                        f'(exit {ran.returncode})\n{ran.stdout}{ran.stderr}')
            except subprocess.TimeoutExpired as error:
                raise HandbookError(f'{demo["path"]}: timeout: {error.cmd}') from error
            print(f'PASS {demo["path"]}', flush=True)
    print(f'{args.compiler}: {len(selected)} demos passed' + (' with ASan/UBSan' if args.sanitize else ''))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('command', choices=('index', 'check', 'run'))
    parser.add_argument('--compiler', default='g++')
    parser.add_argument('--section')
    parser.add_argument('--id')
    parser.add_argument('--sanitize', action='store_true')
    args = parser.parse_args()
    try:
        demos = index_or_check('check' if args.command == 'run' else args.command)
        if args.command == 'run':
            run_demos(demos, args)
    except (HandbookError, OSError) as error:
        print(f'ERROR: {error}', file=sys.stderr)
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
