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

- 用户说 "学完了", "学会了" 或 "记录已学习" 时, 根据对话定位 demo, 代为执行 `python3 tools/learning.py learn <id或路径>`. 支持多个 demo; 每次确认后更新按文件夹层级缩进到 demo.cpp 的树形学习清单. 指代不明确时询问具体文件.
- 清单的 demo 行使用小图标表示三种状态, 保留学习时间; 图例统一放在顶部. 时间自动保存为 `MM-DD HH:MM`, 使用本机时区. 学完以用户确认为依据.
- 查看进度或开始后续学习任务时执行 `python3 tools/learning.py progress`, 按需打开 根目录 `LEARNING.md`. `index` 和 `check` 也会刷新已有记录的进度表.
- 完整 CPP 内容的 SHA-256 与学习时一致则显示已学习, 有变化则显示待复习. 复习确认后更新记录. 稳定 id 关联学习记录.
- 根目录 `LEARNING.md` 是正式的树形学习清单, 每次学习确认或进度刷新时自动更新. 内容指纹与时间保存在本地 `codex-output/learning/progress.json`, 由 Git 忽略.

# 文件存放规则

- Codex 生成的分析文档, 报告, 临时脚本, 测试输出及其他辅助文件统一放在项目根目录的 `codex-output/`, 可按任务建立子目录.
- 运行工具时显式指定输出目录, 默认输出位置使用 `codex-output/`.
- 修改现有项目文件时在原位置修改; 正式功能新增的源码和配置按项目结构存放.
- 用户明确指定输出路径时, 使用用户指定的路径.
- `codex-output/` 仅在本地保留, 由 Git 忽略; 提交内容包含正式项目文件.
