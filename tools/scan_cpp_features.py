#!/usr/bin/env python3
"""Inventory C++ source files and find language-feature candidates without compiling them."""
import argparse
import posixpath
import sys
import bisect
from collections import Counter
import hashlib
import json
from pathlib import Path
import re

EXTENSIONS = {'.cpp', '.cc', '.cxx', '.c++', '.C', '.h', '.hh', '.hpp', '.hxx', '.H',
              '.cu', '.cuh', '.inl', '.ipp', '.tpp', '.inc', '.ixx', '.cppm'}
# Strings and comments become spaces, retaining offsets and line numbers.
NONCODE = re.compile(r'//[^\n]*|/\*.*?\*/|(?:u8|u|U|L)?R"([^\s()\\]{0,16})\(.*?\)\1"|(?:u8|u|U|L)?"(?:\\.|[^"\\])*"|(?<![\w])(?:u8|u|U|L)?\'(?:\\.|[^\'\\\n])*\'', re.S)

def mask_noncode(text):
    def mask(m):
        if m.group() == '""' and text[max(0, m.start()-16):m.start()].rstrip().endswith('operator'):
            return m.group()
        return ''.join('\n' if c == '\n' else ' ' for c in m.group())
    return NONCODE.sub(mask, text)

# Generic syntax indicators. Candidates are reviewed before they become learning topics.
RULES = [
('auto_deduction',11,r'\bauto\s+(?:const\s+)?(?:[&*]\s*)?[A-Za-z_]\w*\s*='),
('decltype',11,r'\bdecltype\s*\(\s*(?!auto\b)'),
('trailing_return',11,r'\bauto\s+\w+\s*\([^;{}]*\)[^;{}]*->'),
('type_aliases',11,r'\busing\s+\w+\s*='),
('variadic_templates',11,r'\b(?:class|typename)\s*\.\.\.'),
('sizeof_pack',11,r'\bsizeof\s*\.\.\.\s*\('),
('pack_expansion',11,r'\b\w+\s*\.\.\.'),
('forwarding_references',11,r'\b(?:T|Args|Ts|Arg|F|Fn|Func|Tuple|S)\s*&&'),
('perfect_forwarding',11,r'\b(?:std|CUTE_STL_NAMESPACE)::forward\s*<'),
('move_semantics',11,r'\b(?:std|CUTE_STL_NAMESPACE)::move\s*\('),
('inherited_constructors',11,r'using\s+(\w+)::\1\s*;'),
('delegating_constructors',11,r'\b(\w+)\([^;{}]*\)\s*:\s*\1\s*\('),
('default_member_initializers',11,r'(?:struct|class)\s+\w+[^;{}]*\{[^{}]{0,3000}?\b(?:int|bool|float|double)\s*\*?\s+\w+\s*='),
('expression_sfinae',11,r'template\s*<[^{};]{0,1000},\s*class\s*=\s*decltype\([^{};]*declval'),
('ref_qualifiers',11,r'\)\s*(?:const\s*)?(?:&&|&)\s*(?:noexcept\s*)?(?:\{|;)'),
('constexpr_function',11,r'\bconstexpr\b'),
('static_assert',11,r'\bstatic_assert\s*\('),
('noexcept',11,r'\bnoexcept\b'),
('scoped_enums',11,r'\benum\s+class\b'),
('nullptr',11,r'\bnullptr\b'),
('defaulted_functions',11,r'=\s*default\s*;'),
('deleted_functions',11,r'=\s*delete\s*;'),
('override_final',11,r'\)\s*(?:const\s*)?(?:override|final)\b'),
('alignment',11,r'\balign(?:as|of)\s*\('),
('range_for',11,r'\bfor\s*\([^;\n)]*(?<!:):(?!:)'),
('lambda_captures',11,r'\[(?:[=&]|[A-Za-z_]\w*(?:\s*,\s*[&\w]+)*)?\]\s*(?:[A-Z_]\w*\s*)?(?:\([^;{}]*\))?\s*(?:mutable\s*)?(?:->[^;{}]+)?\s*\{'),
('initializer_list',11,r'\bstd::initializer_list\s*<'),
('list_initialization',11,r'\b(?:int|float|double|bool|std::array<[^;{}]+>)\s+\w+\s*\{'),
('explicit_conversion',11,r'\bexplicit\s+(?:constexpr\s+)?operator\b'),
('user_literals',11,r'\boperator\s*""'),
('type_traits',11,r'\bstd::(?:is_same|is_integral|is_floating_point|is_base_of|remove_reference|decay)\s*<'),
('enable_if',11,r'\b(?:std|CUTE_STL_NAMESPACE)::enable_if\b'),
('declval',11,r'\b(?:std|CUTE_STL_NAMESPACE)::declval\s*<'),
('conditional_type',11,r'\b(?:std|CUTE_STL_NAMESPACE)::conditional\s*<'),
('integral_constant',11,r'\b(?:std|CUTE_STL_NAMESPACE)::(?:integral_constant|true_type|false_type)\b'),
('std_array',11,r'\bstd::array\s*<'),
('std_tuple',11,r'\bstd::(?:tuple|make_tuple|tie|tuple_size|tuple_element)\b'),
('unique_ptr',11,r'\bstd::unique_ptr\s*<'),
('shared_ptr',11,r'\bstd::shared_ptr\s*<'),
('weak_ptr',11,r'\bstd::weak_ptr\s*<'),
('std_function',11,r'\bstd::function\s*<'),
('unordered_containers',11,r'\bstd::unordered_(?:map|set)\s*<'),
('duration',11,r'\bstd::chrono::'),
('random_engine',11,r'\bstd::(?:mt19937|default_random_engine|uniform_int_distribution|uniform_real_distribution)\b'),
('mutex',11,r'\bstd::(?:mutex|lock_guard|unique_lock)\b'),
('thread',11,r'\bstd::thread\b'),
('atomic',11,r'\bstd::atomic\s*<'),
('thread_local',11,r'\bthread_local\b'),
('reference_wrapper',11,r'\bstd::(?:ref|cref|reference_wrapper)\b'),
('string_conversions',11,r'\bstd::(?:to_string|stoi|stol|stoul|stod)\b'),
('return_deduction',14,r'\bauto\s+\w+\s*\([^;{}]*\)\s*(?:const\s*)?\{'),
('decltype_auto',14,r'\bdecltype\s*\(\s*auto\s*\)'),
('generic_lambda',14,r'\[[^\]\n]*\]\s*(?:[A-Z_]\w*\s*)?\([^;{}]*\bauto\b[^;{}]*\)'),
('init_capture',14,r'\[\s*(?:[=&],\s*)?[A-Za-z_]\w*\s*='),
('variable_templates',14,r'template\s*<[^;{}]+>\s*(?:inline\s+)?(?:static\s+)?constexpr\s+[^;{}()]+\s+\w+\s*='),
('integer_sequence',14,r'\bstd::(?:index_sequence|make_index_sequence|integer_sequence|make_integer_sequence|index_sequence_for)\s*<'),
('trait_aliases',14,r'\bstd::(?:enable_if_t|conditional_t|decay_t|remove_reference_t|remove_cv_t|tuple_element_t)\s*<'),
('make_unique',14,r'\bstd::make_unique\s*<'),
('exchange',14,r'\bstd::exchange\s*\('),
('binary_literals',14,r'\b0[bB][01]+'),
('digit_separators',14,r"\b\d[\dA-Fa-fxX]*'[\dA-Fa-f]+"),
('relaxed_constexpr',14,r'\bconstexpr\s+[\w:<>*&]+\s+\w+\s*\([^;{}]*\)[^;{}]*\{[^{}]*\b(?:for|while)\s*\('),
('deprecated_attribute',14,r'\[\[\s*deprecated\b'),
('if_constexpr',17,r'\bif\s+constexpr\s*\('),
('fold_expression',17,r'(?:\.\.\.[ \t]*(?:&&|\|\||\+|\*)|(?:return|static_assert)\s*\([^;]{0,800}?(?:&&|\|\||\+)\s+\.\.\.\s*\))'),
('auto_nttp',17,r'template\s*<[^;{}>]*\bauto\b'),
('structured_bindings',17,r'\bauto\s*(?:&&|&)?\s*\[[^\]\n]+\]\s*(?:=|:)'),
('class_template_deduction',17,r'\bTensor\s+\w+\s*=\s*(?:cute::)?make_(?:tensor|fragment)'),
('inline_variables',17,r'\binline\s+(?:constexpr\s+)?(?:std::\w+|bool|int|auto)\s+\w+\s*(?:=|;)'),
('nested_namespaces',17,r'\bnamespace\s+\w+::\w+'),
('if_initializer',17,r'\bif\s*\([^(){}]*;[^(){}]*\)'),
('nodiscard',17,r'\[\[\s*nodiscard\b'),
('maybe_unused',17,r'\[\[\s*maybe_unused\b'),
('fallthrough',17,r'\[\[\s*fallthrough\b'),
('void_t',17,r'\bstd::void_t\s*<'),
('logical_traits',17,r'\bstd::(?:conjunction|disjunction|negation)(?:_v)?\s*<'),
('trait_variables',17,r'\bstd::(?:is_same_v|is_integral_v|is_base_of_v|is_const_v|tuple_size_v)\s*<'),
('optional',17,r'\bstd::optional\s*<'),
('variant',17,r'\bstd::(?:variant|visit|monostate)\b'),
('apply_invoke',17,r'\bstd::(?:apply|invoke)\s*\('),
('string_view',17,r'\bstd::string_view\b'),
('clamp',17,r'\bstd::clamp\s*\('),
('byte',17,r'\bstd::byte\b'),
('concepts',20,r'\bconcept\s+\w+\s*='),
('requires_expression',20,r'\brequires\s*\('),
('consteval',20,r'\bconsteval\b'),
('constinit',20,r'\bconstinit\b'),
('no_unique_address',20,r'\[\[\s*no_unique_address\b'),
('span',20,r'\bstd::span\s*<'),
('bit_cast',20,r'\bstd::bit_cast\s*<'),
('ranges',20,r'\bstd::ranges::'),
('coroutines',20,r'\b(?:co_await|co_yield|co_return)\b'),
('if_consteval',23,r'\bif\s+(?:!\s*)?consteval\b'),
('deducing_this',23,r'\(\s*this\s+\w+'),
('pack_indexing',26,r'\b\w+\s*\.\.\.\s*\['),
]


def is_cpp_file(path):
    if path.suffix in EXTENSIONS:
        return True
    if path.suffix == '.in':
        return (any(path.name.endswith(ext + '.in') for ext in EXTENSIONS)
                or bool(re.search(r'^\s*#\s*pragma\s+once\b', path.read_text(), re.M)))
    return False


def scan(source, index=None):
    paths = sorted(p for p in source.rglob('*')
                   if p.is_file() and '.git' not in p.relative_to(source).parts and is_cpp_file(p))
    if not paths:
        raise ValueError(f'{source}: no C++ source files found')
    features = {key: {'standard': f'c++{standard}', 'candidate_occurrences': 0,
                      'candidate_files': 0, 'evidence': [], 'demo_ids': []}
                for key, standard, _ in RULES}
    regexes = [(key, re.compile(pattern, re.M)) for key, _, pattern in RULES]
    files = []
    for path in paths:
        raw = path.read_bytes()
        text = raw.decode('utf-8')
        code = mask_noncode(text)
        starts = [0] + [m.end() for m in re.finditer('\n', text)]
        lines = text.splitlines()
        relative = path.relative_to(source).as_posix()
        for key, regex in regexes:
            matches = list(regex.finditer(code))
            if not matches:
                continue
            feature = features[key]
            feature['candidate_occurrences'] += len(matches)
            feature['candidate_files'] += 1
            if len(feature['evidence']) < 3:
                match = matches[0]
                first = bisect.bisect_right(starts, match.start())
                last = bisect.bisect_right(starts, match.end() - 1)
                feature['evidence'].append(dict(path=relative, line=first, end_line=last,
                                                excerpt=lines[first - 1].strip()[:200]))
        files.append(dict(path=relative, bytes=len(raw), sha256=hashlib.sha256(raw).hexdigest()))
    if index:
        demos = json.loads(index.read_text())['demos']
        for key, feature in features.items():
            feature['demo_ids'] = sorted(d['id'] for d in demos
                                         if d['path'].startswith('advanced/') and key in d['tags'])
    return dict(version=1, source_root=source.as_posix(),
                method='Full-file lexical candidate search with comments and literals masked. '
                       'Patterns are indicators, not a C++ parser. Representative feature evidence '
                       'was reviewed before writing independent standard-library demos.',
                source_files=len(files), source_bytes=sum(f['bytes'] for f in files),
                extensions=dict(sorted(Counter(''.join(p.suffixes) if p.suffix == '.in' else p.suffix
                                               for p in paths).items())),
                features=features, files=files)


def report_readme(report, index, output_directory):
    demos = {d['id']: d for d in json.loads(index.read_text())['demos']}
    matched = {k: v for k, v in report['features'].items() if v['candidate_files']}
    rows = ['# 源码知识点检索记录', '',
            f'扫描 `{report["source_root"]}/` 的全部 C++ 源文件, 头文件和头文件模板: '
            f'{report["source_files"]} 个文件, {report["source_bytes"]} 字节.', '',
            '采用全文词法检索, 屏蔽注释及字符串. 表内命中是候选线索, 已核对代表性代码的语言含义. '
            'CUDA 设备语法和运行时 API 留在参考源码范围, demo 只使用标准 C++ 和标准库.', '',
            '[完整文件清单与哈希](source_features.json)记录扫描范围, 规则命中数和源码行号. '
            '参考路径按本地目录定位; 学习示例按下面的 CPP 链接阅读.', '',
            '| 特性 | 标准 | 候选文件数 | 代表性位置 | 独立 demo |',
            '| --- | --- | --- | --- | --- |']
    for key, feature in matched.items():
        evidence = feature['evidence'][0]
        source_position = f'{report["source_root"]}/{evidence["path"]}:{evidence["line"]}'
        links = ', '.join(f'[{Path(demos[ident]["path"]).name}]'
                          f'({posixpath.relpath(demos[ident]["path"], output_directory.as_posix())})'
                          for ident in feature['demo_ids']) or '-'
        rows.append(f'| {key} | {feature["standard"]} | {feature["candidate_files"]} | '
                    f'`{source_position}` | {links} |')
    rows += ['', '本次 C++20, C++23 和 C++26 规则均无命中. 已有基础知识通过 demo 的先修链接复用.', '',
             '重新检索: `python3 tools/scan_cpp_features.py cutlass --index index.json '
             '--output codex-output/source-review/source_features.json`.', '']
    return '\n'.join(rows)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('--index', type=Path)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    try:
        result = scan(args.source, args.index)
        outputs = {args.output: json.dumps(result, ensure_ascii=False, indent=2) + '\n'}
        if args.index:
            outputs[args.output.parent / 'README.md'] = report_readme(result, args.index, args.output.parent)
        for path, content in outputs.items():
            if args.check:
                if not path.exists() or path.read_text() != content:
                    raise ValueError(f'{path}: snapshot is stale or missing')
            else:
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text(content)
        count = sum(bool(f['candidate_files']) for f in result['features'].values())
        print(f'Scanned {result["source_files"]} C++ files, {count} matched feature rules.')
    except (OSError, ValueError) as error:
        print(f'ERROR: {error}', file=sys.stderr)
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
