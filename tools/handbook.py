#!/usr/bin/env python3
"""Generate demo indexes, validate metadata, compile and run independent demos."""
import argparse
import json
import posixpath
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import unicodedata

ROOT = Path(__file__).resolve().parents[1]
STANDARDS = ('c++98', 'c++03', 'c++11', 'c++14', 'c++17', 'c++20', 'c++23', 'c++26')
FIELDS = {'id', 'title', 'standard', 'section', 'kind', 'tags', 'knowledge_points',
          'prerequisites', 'references', 'learned'}
META = re.compile(r'\A/\* demo-meta\s*(\{.*?\})\s*\*/', re.S)
REFERENCE = re.compile(r'https://en\.cppreference\.com/(?:w/)?cpp/[^?#]+(?:#[^ ]+)?\Z')


class HandbookError(Exception):
    pass


def read_json(path):
    try:
        return json.loads(path.read_text(encoding='utf-8'))
    except (OSError, ValueError) as error:
        raise HandbookError(f'{path}: {error}') from error


def load_demo(path, root=ROOT, source=None):
    relative = path.relative_to(root).as_posix()
    source = path.read_text(encoding='utf-8') if source is None else source
    match = META.match(source)
    if not match:
        raise HandbookError(f'{relative}: missing leading demo-meta JSON')
    try:
        meta = json.loads(match.group(1))
    except ValueError as error:
        raise HandbookError(f'{relative}: invalid metadata: {error}') from error
    if not isinstance(meta, dict) or set(meta) != FIELDS:
        raise HandbookError(f'{relative}: metadata fields must be {sorted(FIELDS)}')
    if not isinstance(meta['learned'], bool):
        raise HandbookError(f'{relative}: learned must be true or false')
    for key in ('id', 'title', 'standard', 'section', 'kind'):
        if not isinstance(meta[key], str) or not meta[key].strip():
            raise HandbookError(f'{relative}: {key} must be a nonempty string')
    for key in ('tags', 'knowledge_points', 'prerequisites', 'references'):
        if not isinstance(meta[key], list) or any(not isinstance(v, str) or not v for v in meta[key]):
            raise HandbookError(f'{relative}: {key} must be a list of nonempty strings')
        if len(meta[key]) != len(set(meta[key])):
            raise HandbookError(f'{relative}: duplicate {key}')
    if not meta['tags'] or not meta['references'] or not meta['knowledge_points']:
        raise HandbookError(f'{relative}: tags, knowledge_points and references are required')
    if any(not point.strip() or '\n' in point or '\r' in point for point in meta['knowledge_points']):
        raise HandbookError(f'{relative}: knowledge_points must contain single-line descriptions')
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
    if path.stem[0].isdigit():
        raise HandbookError(f'{relative}: CPP filenames must start with a name, without a number prefix')
    lines = len(source.splitlines())
    if parts[0] == 'basic' and lines > 200:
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
    paths = sorted(p for area in ('basic', 'advanced') for p in (root / area).rglob('*.cpp'))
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


def validate_curriculum(demos, root=ROOT, area='basic'):
    path = root / ('curriculum.json' if area == 'basic' else 'advanced/curriculum.json')
    actual = {demo['id']: demo for demo in demos if demo['path'].startswith(area + '/')}
    if area == 'advanced' and not actual and not path.exists():
        return []
    curriculum = read_json(path)
    if not isinstance(curriculum, dict) or curriculum.get('version') != 1:
        raise HandbookError('curriculum.json: expected version 1')
    sections = curriculum.get('sections')
    if not isinstance(sections, list) or not sections:
        raise HandbookError('curriculum.json: nonempty sections required')
    listed, section_ids = set(), set()
    for section in sections:
        fields = {'id', 'title', 'summary', 'track', 'demos'}
        if area == 'advanced':
            fields.add('standard')
        if not isinstance(section, dict) or set(section) != fields:
            raise HandbookError('curriculum.json: invalid section fields')
        standard = section.get('standard')
        section_key = (standard, section['id'])
        if area == 'advanced' and standard not in STANDARDS[2:]:
            raise HandbookError('advanced/curriculum.json: invalid standard')
        if (not isinstance(section['id'], str) or section_key in section_ids
                or not isinstance(section['title'], str) or not section['title']
                or not isinstance(section['summary'], str) or not section['summary'].strip()
                or section['track'] not in ('core', 'supplement')
                or not isinstance(section['demos'], list) or not section['demos']):
            raise HandbookError('curriculum.json: invalid or duplicate section')
        if any(c in section['summary'] for c in '\n\r') or any(
                ord(c) > 127 and unicodedata.category(c)[0] in 'PSZ' for c in section['summary']):
            raise HandbookError('curriculum.json: summary must use a single line and halfwidth symbols')
        section_ids.add(section_key)
        for ident in section['demos']:
            if not isinstance(ident, str) or ident not in actual or ident in listed:
                raise HandbookError(f'curriculum.json: missing or duplicate demo {ident}')
            if (actual[ident]['section'] != section['id']
                    or (standard and actual[ident]['standard'] != standard)):
                raise HandbookError(f'curriculum.json: wrong section for {ident}')
            listed.add(ident)
    if listed != set(actual):
        raise HandbookError(f'curriculum.json: unlisted {area} demos {sorted(set(actual) - listed)}')
    return sections


def cpp11_learning_order(sections, by_id):
    # The curriculum lists topics. Visit C++11 prerequisites before each demo,
    # including prerequisites in another topic, to form a single reading order.
    ordered = {}

    def visit(ident):
        if ident in ordered:
            return
        for prerequisite in by_id[ident]['prerequisites']:
            demo = by_id[prerequisite]
            if demo['standard'] == 'c++11':
                visit(prerequisite)
            elif demo['standard'] not in ('c++98', 'c++03'):
                raise HandbookError(f'{ident}: C++11 prerequisite {prerequisite} requires '
                                    f'{demo["standard"]}')
        ordered[ident] = by_id[ident]

    for section in sections:
        for ident in section['demos']:
            visit(ident)
    return ordered.values()


def generated(demos, sections, advanced_sections=(), learning_status=None):
    by_id = {demo['id']: demo for demo in demos}
    learning_status = learning_status or {}

    def mark(ident):
        return '[x]' if learning_status.get(ident, {}).get('learned', False) else '[ ]'

    marker = '<!-- Generated by tools/handbook.py index. -->'
    outputs = {'index.json': json.dumps({'version': 1, 'demos': demos}, ensure_ascii=False, indent=2) + '\n'}
    lines = ['# 基础导览', '', marker, '',
             '按目录顺序学习主线, 按需查阅补充专题. 每个主题 README 列出 demo, 小知识点和先修 .cpp.', '']
    for track, title in (('core', '基础主线'), ('supplement', '补充专题')):
        selected = [section for section in sections if section['track'] == track]
        if not selected:
            continue
        lines += [f'## {title}', '', '| 文件夹 | 主题 | 学习内容 |', '| --- | --- | --- |']
        for section in selected:
            lines.append(f'| [{section["id"]}/]({section["id"]}/README.md) | '
                         f'{cell(section["title"])} | {cell(section["summary"])} |')
        lines.append('')
    outputs['basic/README.md'] = '\n'.join(lines)
    for section in sections:
        directory = f'basic/{section["id"]}'
        lines = [f'# {section["title"]}', '', marker, '', section['summary'], '',
                 '[基础导览](../README.md)', '',
                 '按表中顺序阅读, 先修文件可按链接补学. 每个 CPP 可独立编译运行.', '',
                 '学完后将已学习列的 `[ ]` 改为 `[x]`, 或将 CPP 顶部的 `learned` 改为 `true`.', '',
                 '| Demo | 小知识点 | 先修 .cpp | 已学习 |', '| --- | --- | --- | --- |']
        for ident in section['demos']:
            demo = by_id[ident]
            prereqs = ', '.join(demo_link(by_id[pre], directory)
                                for pre in demo['prerequisites']) or '无'
            points = '; '.join(cell(point) for point in demo['knowledge_points'])
            lines.append(f'| {demo_link(demo, directory)}: {cell(demo["title"])} | {points} | {prereqs} | {mark(ident)} |')
        lines.append('')
        outputs[f'{directory}/README.md'] = '\n'.join(lines)
    if advanced_sections:
        lines = ['# 高级主题', '', marker, '',
                 '按所需标准选择主题, 从先修 .cpp 链接补学基础. 每个示例独立编译运行.', '',
                 '| 标准 | 主题 |', '| --- | --- |']
        for standard in STANDARDS[2:]:
            selected = [s for s in advanced_sections if s['standard'] == standard]
            if not selected:
                continue
            label = standard.upper()
            folder = standard.replace('c++', 'cpp')
            lines.append(f'| [{label}]({folder}/README.md) | '
                         + ', '.join(cell(s['title']) for s in selected) + ' |')
            standard_lines = [f'# {label}', '', marker, '', '[高级主题](../README.md)', '']
            learning_order = list(cpp11_learning_order(selected, by_id)) if standard == 'c++11' else []
            if learning_order:
                standard_lines += ['[从第一个示例开始](#学习顺序)', '',
                                   '## 按主题查阅', '']
            standard_lines += ['| 文件夹 | 主题 | 学习内容 |', '| --- | --- | --- |']
            for section in selected:
                standard_lines.append(f'| [{section["id"]}/]({section["id"]}/README.md) | '
                                      f'{cell(section["title"])} | {cell(section["summary"])} |')
                directory = f'advanced/{folder}/{section["id"]}'
                overview = (f'[{label} 学习顺序](../README.md#学习顺序)' if learning_order
                            else f'[{label} 导览](../README.md)')
                topic_lines = [f'# {section["title"]}', '', marker, '', section['summary'], '', overview, '',
                               '学完后将已学习列的 `[ ]` 改为 `[x]`, 或将 CPP 顶部的 `learned` 改为 `true`.', '',
                               '| Demo | 小知识点 | 先修 .cpp | 已学习 |', '| --- | --- | --- | --- |']
                if learning_order:
                    topic_demos = [demo for demo in learning_order if demo['section'] == section['id']]
                else:
                    topic_demos = [by_id[ident] for ident in section['demos']]
                for demo in topic_demos:
                    ident = demo['id']
                    prereqs = ', '.join(demo_link(by_id[pre], directory)
                                        for pre in demo['prerequisites']) or '无'
                    points = '; '.join(cell(point) for point in demo['knowledge_points'])
                    topic_lines.append(f'| {demo_link(demo, directory)}: {cell(demo["title"])} | '
                                       f'{points} | {prereqs} | {mark(ident)} |')
                outputs[f'{directory}/README.md'] = '\n'.join(topic_lines) + '\n'
            directory = f'advanced/{folder}'
            if learning_order:
                standard_lines += ['', '## 学习顺序', '',
                                   '按先修关系跨主题排列. 基础先修见各主题的先修 .cpp 列.', '']
                for position, demo in enumerate(learning_order, start=1):
                    standard_lines.append(f'{position}. {demo_link(demo, directory)}: {demo["title"]}')
            outputs[f'{directory}/README.md'] = '\n'.join(standard_lines) + '\n'
        outputs['advanced/README.md'] = '\n'.join(lines) + '\n'
    return outputs


def cell(text):
    return text.replace('&', '&amp;').replace('|', '&#124;').replace('<', '&lt;').replace('>', '&gt;')


def demo_link(demo, directory):
    path = demo['path']
    return f'[{Path(path).name}]({posixpath.relpath(path, directory)})'


def index_or_check(mode, root=ROOT):
    demos = collect(root)
    sections = validate_curriculum(demos, root)
    advanced_sections = validate_curriculum(demos, root, 'advanced')
    if __package__:
        from . import learning
    else:
        sys.modules.setdefault('handbook', sys.modules[__name__])
        import learning
    statuses = learning.read_statuses(demos, root, require_consistent=(mode == 'check'))
    for name, content in generated(demos, sections, advanced_sections, statuses).items():
        path = root / name
        if mode == 'index':
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(content, encoding='utf-8')
        elif not path.exists() or path.read_text(encoding='utf-8') != content:
            raise HandbookError(f'{name}: stale or missing; run python3 tools/handbook.py index')
    print(f'{mode}: {len(demos)} demos, {len(sections)} basic / '
          f'{len(advanced_sections)} advanced sections OK')
    return demos


def run_demos(demos, args, root=ROOT):
    selected = [demo for demo in demos
                if (not args.section or demo['section'] == args.section)
                and (not args.id or demo['id'] == args.id)
                and (not getattr(args, 'area', None) or demo['path'].startswith(args.area + '/'))
                and (not getattr(args, 'standard', None) or demo['standard'] == args.standard)]
    if not selected:
        raise HandbookError('no demos match the requested selection')
    if not shutil.which(args.compiler):
        raise HandbookError(f'compiler unavailable: {args.compiler}')
    output = Path(getattr(args, 'output_dir', None) or root / 'codex-output' / 'runs').resolve()
    output.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix='cpp-handbook-', dir=output) as directory:
        for number, demo in enumerate(selected):
            executable = Path(directory) / f'demo-{number}'
            command = [args.compiler, '-std=' + demo['standard'], '-Wall', '-Wextra',
                       '-Werror', '-pedantic-errors', '-UNDEBUG', '-pthread']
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
    parser.add_argument('--area', choices=('basic', 'advanced'))
    parser.add_argument('--standard', choices=STANDARDS)
    parser.add_argument('--sanitize', action='store_true')
    parser.add_argument('--output-dir', type=Path, default=ROOT / 'codex-output' / 'runs')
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
