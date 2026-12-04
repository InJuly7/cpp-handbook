---
name: cpp-handbook-maintainer
description: 为 cpp-handbook 新增或维护独立 C++ demo, 通过 PR 交付. 用于学习特性, 理解概念和整理示例.
---

# C++ handbook 维护

分析文档, 报告, 临时脚本和测试输出放在根目录 `codex-output/` 的任务子目录, 仅在本地保留. 运行工具时显式指定输出目录. 现有项目文件原位修改, 正式源码和配置按项目结构存放; 用户指定路径优先.

学习记录: 用户说 "学完了", "学会了" 或 "记录已学习" 时, 根据当前对话确定 demo, 执行 `python3 tools/learning.py learn <id或路径>` 并给出简短结果. 支持一次记录多个 demo, 每次确认后自动更新根目录 `LEARNING.md` 中按文件夹层级缩进到 demo.cpp 的树形学习清单. 需要明确指代时询问具体文件. 清单的 demo 行使用小图标表示状态, 图例放在顶部. 时间自动记录为 `MM-DD HH:MM`. 查看进度或开始后续学习任务时执行 `python3 tools/learning.py progress`, 可打开本地进度表. 以用户确认作为学完依据. 文件内容改变后自动显示待复习, 复习确认后重新记录. 正式学习清单位于根目录 `LEARNING.md`, 内容指纹与时间保存在本地 `codex-output/learning/progress.json`.

1. 读取仓库 `AGENTS.md`, `curriculum.json` 和相关 demo. 按本次学习问题选一个明确主题, 查阅具体 cppreference 页面确认引入版本.

2. 按文件实际所需的最高标准分类, 同步目录和 `standard` 元信息:
   - `basic/` 统一存放 C++11 之前的能力.
   - C++11 起的特性放 `advanced/cpp11`, `cpp14`, `cpp17`, `cpp20`, `cpp23` 或 `cpp26`. 例如智能指针和 Lambda 从 C++11 开始, `make_unique` 需要 C++14.
   - 知识归属和 `standard` 元信息以代码实际所需的语言标准为准.

3. 使用主题名.cpp 编写独立示例, 以代码和少量中文注释展示知识. 中文文字保留, 所有标点, 空格和符号统一使用半角形式.
   - 编写注释前沿 `prerequisites` 检查先修 CPP, 先完成先修文件的重点注释, 再处理当前文件. 当前注释围绕本 demo 的 `knowledge_points`, 已由先修讲清的内容直接使用.
   - 每个文件可直接独立编译运行, 依赖仅限标准库头文件, 所需数据和逻辑均包含在当前 CPP 中.
   - 每个文件总行数上限为 200 行, 包含元信息, 注释和空行. 较大主题拆成多个独立示例.
   - 示例结果由 `assert` 呈现, C++11 起也可用 `static_assert`. 必需操作先执行, 再断言结果.
   - 示例使用标准定义的行为, 断言验证标准保证的结果. 错误用法以简短注释标记.

4. 维护元信息与学习导览:
   - 顶部 `demo-meta` JSON 包含 id, title, standard, section, kind, tags, knowledge_points, prerequisites, references. id 使用 `basic.<section>.<filename>` 或 `advanced.<section>.<filename>`, 保持稳定.
   - knowledge_points 列出代码实际展示的小知识点, prerequisites 引用具体先修 CPP 的稳定 id, references 指向实际查阅的具体 cppreference 页面.
   - `curriculum.json` 和 `advanced/curriculum.json` 保存学习顺序与章节 summary. 用工具生成基础与高级导览, 各标准和主题的 `README.md` 及 `index.json`. 主题 README 列出 demo, 小知识点和先修 .cpp 链接.

5. 验证后通过 `codex/` 分支向 `https://github.com/InJuly7/cpp-handbook` 提交 PR. 任何新增 CPP 的请求都走此流程, 包括学习特性, 理解概念和整理示例; 修改或移动 demo 也一样. 交付以 PR 为终点, 合并由用户决定.
   - 执行 `python3 tools/handbook.py index`, `python3 tools/handbook.py check`, `python3 -m unittest discover -s tests`.
   - 用 GCC 和 Clang 的对应严格标准模式编译并运行所有受影响示例, 保持断言启用. 完整基础区交付时运行全部示例.
   - 验证结果区分通过, 失败和跳过. 工具, 文件, 编译器或远端权限缺失时说明具体阻碍并保留本地分支, 远端条件具备后继续提交 PR.
   - 交付简要列出 PR 链接, 主题, 标准和实际验证结果.
