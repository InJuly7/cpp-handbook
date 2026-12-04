# C++ Handbook

从[基础目录](basic/README.md)开始. 每个 CPP 是一个独立示例, 用代码, 少量注释和断言学习.

学完一个或多个 demo 后, 在对应主题文件夹的 `README.md` 中, 将 "已学习" 列的 `[ ]` 改为 `[x]`. Codex 提交 PR 前会扫描一次勾选并刷新[学习清单](LEARNING.md), 你也可以执行 `python3 tools/learning.py progress` 同步.

学习清单按目录缩进到 demo.cpp, 每级目录显示 demo 总数和已学习/未学习数量. 首次同步勾选时记录本机时间, 格式为 `MM-DD HH:MM`. `index` 和 `check` 保留手动勾选. 格式化, 注释整理和普通内容更新保留学习状态; 用户让 Codex 给 demo 添加 C++ 代码后, Codex 使用 `python3 tools/learning.py reset <id或路径> ...` 将对应 demo 设为未学习. 时间缓存在本地 `codex-output/learning/progress.json`, 由 Git 忽略.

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
