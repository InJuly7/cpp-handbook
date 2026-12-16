# 仓库约定

- 默认在当前工作区本地新增, 修改或移动 CPP demo. 仅在用户明确要求时创建 PR, 并通过 `codex/` 分支交付. PR 默认以 main 为目标分支, 除非用户明确指定其他目标. 不直接推送默认分支, 不自行合并 PR.
- `basic/` 统一存放 C++11 之前的能力; `advanced/cpp11` 到 `advanced/cpp26` 按文件实际所需的最高标准分类. 编译器选项不改变知识归属.
- CPP 使用主题名作为文件名. 一个 CPP 只讲一个明确主题, 可直接独立编译运行; 只依赖标准库, 不引用项目文件, 其他 demo, 外部输入或第三方库. `basic/` 中的 CPP 包括元信息和空行在内不超过 200 行. C++11 起的 demo 无固定行数上限.
- 以代码, 少量中文注释, `assert` 为主; C++11 之后可用 `static_assert`. 不写配套长篇教程, 不通过打印观察结果. 不把求值所必需的操作放进 assert.
- 不执行未定义行为, 不断言未指定行为, 平台固定大小, 地址或优化效果; 不能编译或链接的错误示例统一使用 /* ... */ 块注释, 按原因, 实测诊断信息, 错误代码段的顺序书写, 标明编译器版本; 错误代码不参与编译. 可编译的运行期错误不得伪写编译报错.
- CPP 顶部的 `/* demo-meta ... */` JSON 是元信息唯一来源: id, learned, title, standard, section, kind, tags, knowledge_points, prerequisites, references. id 稳定, references 指向具体 cppreference 页面.
- `curriculum.json` 和 `advanced/curriculum.json` 分别是基础与高级主题清单; 新增条目需同步它. `curriculum.json` 的 summary 介绍章节主题; CPP 的 knowledge_points 列出小知识点, prerequisites 链接先修 CPP. `basic/README.md`, `advanced/README.md`, 各标准与主题目录的 `README.md` 和 `index.json` 统一生成.
- 学习顺序和知识领域相互独立; 同一领域可跨基础与高级部分, 避免复制同一 demo.
- 修改后执行 `python3 tools/handbook.py index`, `python3 tools/handbook.py check`, `python3 -m unittest discover -s tests`, 并用 GCC 和 Clang 的严格标准模式运行所有受影响示例. 完整基础区交付时运行全部示例.
- 优先使用仓库技能 `.agents/skills/cpp-handbook-maintainer/SKILL.md` 处理后续学习与维护请求.
- 编写或整理 CPP 注释时参考 [C++ 代码读法与常用术语](CPP_WORDING.md). `cpp-wording/` 的用途是"给出代码, 怎样准确地读出来": 各主题只用代码加读法注释, 按语法分类, 不用表格, 不扩展运行现象, 后果, 原理, 使用建议或错误示范. 新增读法时补充对应主题; 命名和编写规则放在命名规范或维护约定中.

- Demo 注释在知识点首次引入处补充准确的代码读法, 使用实际标识符, 并保留原有知识点说明. 首次引入按课程顺序与 `prerequisites` 判断; 已由先修讲过的语法直接使用, 不逐行补注释. `cpp-wording/` 只提供读法, demo 可继续说明当前知识点的行为与限制.

# 学习记录

- 用户可编辑 CPP 顶部元数据的 `learned: true/false`, 主题 `README.md` 的 `[x]/[ ]`, 或 `LEARNING.md` 的已学习/未学习图标.
- 提交 PR 前执行一次 `python3 tools/learning.py progress`, 合并并同步三处状态. 任一处为已学习时, 三处统一为已学习. `check` 检查状态一致性并提示同步命令.
- `LEARNING.md` 按文件夹层级提供可点击折叠的列表到 demo.cpp, 每级目录显示 demo 总数及已学习/总数. demo 使用两种状态图标, 学习时间保存为本机时区的 `MM-DD HH:MM`.
- 用户让 Codex 给 demo 添加 C++ 代码后, 执行 `python3 tools/learning.py reset <id或路径> ...`, 将对应 demo 的三处状态设为未学习. 格式化, 注释整理和用户自行修改保留学习状态.
- 新 demo 的 `learned` 初始值为 `false`. 稳定 id 关联本地时间缓存 `codex-output/learning/progress.json`.

# 文件存放规则

- Codex 生成的分析文档, 报告, 临时脚本, 测试输出及其他辅助文件统一放在项目根目录的 `codex-output/`, 可按任务建立子目录.
- 运行工具时显式指定输出目录, 默认输出位置使用 `codex-output/`.
- 修改现有项目文件时在原位置修改; 正式功能新增的源码和配置按项目结构存放.
- 用户明确指定输出路径时, 使用用户指定的路径.
- `codex-output/` 仅在本地保留, 由 Git 忽略; 提交内容包含正式项目文件.
