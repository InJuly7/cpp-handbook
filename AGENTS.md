# 仓库约定

- 所有新增, 修改, 移动 CPP demo 的工作都在 `codex/` 分支通过 PR 交付; 不直接推送默认分支, 不自行合并 PR.
- `basic/` 统一存放 C++11 之前的能力; `advanced/cpp11` 到 `advanced/cpp26` 按文件实际所需的最高标准分类. 编译器选项不改变知识归属.
- CPP 使用主题名作为文件名. 一个 CPP 只讲一个明确主题, 可直接独立编译运行; 只依赖标准库, 不引用项目文件, 其他 demo, 外部输入或第三方库. 包括元信息和空行在内不超过 200 行.
- 以代码, 少量中文注释, `assert` 为主; C++11 之后可用 `static_assert`. 不写配套长篇教程, 不通过打印观察结果. 不把求值所必需的操作放进 assert.
- 不执行未定义行为, 不断言未指定行为, 平台固定大小, 地址或优化效果; 错误用法可用一行不执行的注释标记.
- CPP 顶部的 `/* demo-meta ... */` JSON 是元信息唯一来源: id, title, standard, section, kind, tags, knowledge_points, prerequisites, references. id 稳定, references 指向具体 cppreference 页面.
- `curriculum.json` 和 `advanced/curriculum.json` 分别是基础与高级主题清单; 新增条目需同步它. `curriculum.json` 的 summary 介绍章节主题; CPP 的 knowledge_points 列出小知识点, prerequisites 链接先修 CPP. `basic/README.md`, `advanced/README.md`, 各标准与主题目录的 `README.md` 和 `index.json` 统一生成.
- 学习顺序和知识领域相互独立; 同一领域可跨基础与高级部分, 避免复制同一 demo.
- 修改后执行 `python3 tools/handbook.py index`, `python3 tools/handbook.py check`, `python3 -m unittest discover -s tests`, 并用 GCC 和 Clang 的严格标准模式运行所有受影响示例. 完整基础区交付时运行全部示例.
- 优先使用仓库技能 `.agents/skills/cpp-handbook-maintainer/SKILL.md` 处理后续学习与维护请求.

# 学习记录

- 用户在主题文件夹 `README.md` 的 "已学习" 列手动把 `[ ]` 改为 `[x]`, 支持一次勾选多个 demo.
- 提交 PR 前执行一次 `python3 tools/learning.py progress`, 扫描 README 勾选并刷新根目录 `LEARNING.md`. `index` 和 `check` 保留 README 勾选.
- `LEARNING.md` 按文件夹层级缩进到 demo.cpp, 每级目录显示 demo 总数及已学习/未学习数量. demo 使用两种状态图标, 学习时间保存为本机时区的 `MM-DD HH:MM`.
- 用户让 Codex 给 demo 添加 C++ 代码后, 执行 `python3 tools/learning.py reset <id或路径> ...`, 将对应 demo 更新为未学习. 格式化, 注释整理, 用户自行修改和普通同步保留 README 中的状态.
- README 勾选是学习状态来源, 稳定 id 关联本地时间缓存 `codex-output/learning/progress.json`. 新 demo 的初始状态为未学习.

# 文件存放规则

- Codex 生成的分析文档, 报告, 临时脚本, 测试输出及其他辅助文件统一放在项目根目录的 `codex-output/`, 可按任务建立子目录.
- 运行工具时显式指定输出目录, 默认输出位置使用 `codex-output/`.
- 修改现有项目文件时在原位置修改; 正式功能新增的源码和配置按项目结构存放.
- 用户明确指定输出路径时, 使用用户指定的路径.
- `codex-output/` 仅在本地保留, 由 Git 忽略; 提交内容包含正式项目文件.
