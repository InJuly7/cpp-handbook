---
name: cpp-handbook-maintainer
description: 为 cpp-handbook 在本地新增或维护独立 C++ demo. 用于学习特性, 理解概念和整理示例.
---

# C++ handbook 维护

分析文档, 报告, 临时脚本和测试输出放在根目录 `codex-output/` 的任务子目录, 仅在本地保留. 运行工具时显式指定输出目录. 现有项目文件原位修改, 正式源码和配置按项目结构存放; 用户指定路径优先.

学习记录: CPP 顶部元数据的 `learned: true/false`, 主题 README 的 `[x]/[ ]` 和 `LEARNING.md` 图标均可编辑. 提交 PR 前执行一次 `python3 tools/learning.py progress`, 合并并同步三处状态, 任一处已学习则统一为已学习. `LEARNING.md` 提供可点击折叠的目录列表, 显示 demo 总数和已学习/总数. 用户让 Codex 给 demo 添加 C++ 代码后, 执行 `python3 tools/learning.py reset <id或路径> ...` 将对应三处状态设为未学习. 新 demo 的 `learned` 为 `false`. 学习时间使用本机时区 `MM-DD HH:MM`, 以稳定 id 缓存在本地 `codex-output/learning/progress.json`.

1. 读取仓库 `AGENTS.md`, `curriculum.json` 和相关 demo. 按本次学习问题选一个明确主题, 查阅具体 cppreference 页面确认引入版本.

2. 按文件实际所需的最高标准分类, 同步目录和 `standard` 元信息:
   - `basic/` 统一存放 C++11 之前的能力.
   - C++11 起的特性放 `advanced/cpp11`, `cpp14`, `cpp17`, `cpp20`, `cpp23` 或 `cpp26`. 例如智能指针和 Lambda 从 C++11 开始, `make_unique` 需要 C++14.
   - 知识归属和 `standard` 元信息以代码实际所需的语言标准为准.

3. 使用主题名.cpp 编写独立示例, 以代码和少量中文注释展示知识. 中文文字保留, 所有标点, 空格和符号统一使用半角形式.
   - 编写注释前沿 `prerequisites` 检查先修 CPP, 先完成先修文件的重点注释, 再处理当前文件. 当前注释围绕本 demo 的 `knowledge_points`, 已由先修讲清的内容直接使用.
   - 每个文件可直接独立编译运行, 依赖仅限标准库头文件, 所需数据和逻辑均包含在当前 CPP 中.
   - `basic/` 中的 CPP 总行数上限为 200 行, 包含元信息, 注释和空行. C++11 起的 demo 无固定行数上限.
   - 示例结果由 `assert` 呈现, C++11 起也可用 `static_assert`. 必需操作先执行, 再断言结果.
   - 示例使用标准定义的行为, 断言验证标准保证的结果. 错误用法以简短注释标记.

4. 维护元信息与学习导览:
   - 顶部 `demo-meta` JSON 包含 id, learned, title, standard, section, kind, tags, knowledge_points, prerequisites, references. id 使用 `basic.<section>.<filename>` 或 `advanced.<section>.<filename>`, 保持稳定.
   - knowledge_points 列出代码实际展示的小知识点, prerequisites 引用具体先修 CPP 的稳定 id, references 指向实际查阅的具体 cppreference 页面.
   - `curriculum.json` 和 `advanced/curriculum.json` 保存学习顺序与章节 summary. 用工具生成基础与高级导览, 各标准和主题的 `README.md` 及 `index.json`. 主题 README 列出 demo, 小知识点和先修 .cpp 链接.

5. 在当前工作区完成修改和验证. 仅在用户明确要求时, 通过 `codex/` 分支向 `https://github.com/InJuly7/cpp-handbook` 提交 PR. 合并由用户决定.
   - 执行 `python3 tools/handbook.py index`, `python3 tools/handbook.py check`, `python3 -m unittest discover -s tests`.
   - 用 GCC 和 Clang 的对应严格标准模式编译并运行所有受影响示例, 保持断言启用. 完整基础区交付时运行全部示例.
   - 交付简要列出主题, 标准和实际验证结果. 如已按要求创建 PR, 附上链接.
