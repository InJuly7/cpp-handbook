# C++ Handbook

从[基础目录](basic/README.md)开始. 每个 CPP 是一个独立示例, 用代码, 少量注释和断言学习.

忘记一个概念怎么说, 或需要组织注释时, 查阅 [C++ 常用说法与注释叙述规范](CPP_WORDING.md): 包含类型名称, 初始化, 引用绑定, 实参形参, 类成员与访问权限的常用说法和句式.

学完 demo 后, 可将 CPP 顶部元数据的 `"learned": false` 改为 `"learned": true`, 在主题 `README.md` 的 "已学习" 列把 `[ ]` 改为 `[x]`, 或在[学习清单](LEARNING.md)中将对应图标改为已学习. 执行 `python3 tools/learning.py progress` 合并并同步三处状态; 任一处已学习时统一为已学习. Codex 提交 PR 前同步一次.

学习清单按目录缩进到 demo.cpp, 每级目录显示 demo 总数和已学习/未学习数量. 首次同步已学习标记时记录本机时间 `MM-DD HH:MM`. 需要将 demo 统一设为未学习时执行 `python3 tools/learning.py reset <id或路径> ...`, 同时清除三处标记. 新 demo 的 `learned` 为 `false`; 格式化和普通内容更新保留状态. 时间缓存在本地 `codex-output/learning/progress.json`, 由 Git 忽略.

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
