# C++ Handbook

从[基础目录](basic/README.md)开始. 每个 CPP 是一个独立示例, 用代码, 少量注释和断言学习.

| 目录 | 内容 |
| --- | --- |
| `basic/` | C++11 之前的语言与标准库知识 |
| [advanced/](advanced/README.md) | 按实际所需的最高标准分类的高级主题 |

`curriculum.json` 定义基础学习顺序, `advanced/curriculum.json` 定义高级主题的标准与学习顺序. CPP 顶部的 `demo-meta` 保存主题, 标准, 小知识点, 前置知识和 cppreference 链接. [基础导览](basic/README.md)介绍各文件夹主题, 每个主题目录的 README 列出 demo, 小知识点和先修 .cpp 链接. 导览, 主题 README 及 [index.json](index.json) 统一生成.

```sh
python3 tools/handbook.py index
python3 tools/handbook.py check
python3 -m unittest discover -s tests
python3 tools/handbook.py run --compiler g++ --output-dir codex-output/runs
python3 tools/handbook.py run --compiler clang++ --output-dir codex-output/runs
python3 tools/handbook.py run --compiler clang++ --sanitize --output-dir codex-output/runs
python3 tools/handbook.py run --area advanced --compiler g++ --output-dir codex-output/runs
python3 tools/handbook.py run --standard c++17 --compiler clang++ --output-dir codex-output/runs
python3 tools/handbook.py run --section 03_control_flow --output-dir codex-output/runs
python3 tools/handbook.py run --id basic.03_control_flow.for_loop --output-dir codex-output/runs
```

单文件编译: `mkdir -p codex-output/manual`, 然后执行 `g++ -std=c++98 -Wall -Wextra -Werror -pedantic-errors basic/03_control_flow/for_loop.cpp -o codex-output/manual/demo`, 再运行 `codex-output/manual/demo`. 编译标准取自文件元信息, 保持断言启用.

所有 CPP 变更通过 `codex/` 分支提交 PR. CI 检查元信息, 行数, 半角符号, 索引与基础清单, 并用 GCC, Clang 和 ASan/UBSan 编译运行示例. 默认分支的 PR 限制由仓库管理员在 GitHub Rulesets 中配置.

分析文档, 报告和测试产物存放在本地 `codex-output/`. 源码检索命令使用 `--output codex-output/source-review/source_features.json` 指定报告路径. 学习内容从[高级主题](advanced/README.md)进入.
