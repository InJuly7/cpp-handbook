# 仓库约定

- 所有新增, 修改, 移动 CPP demo 的工作都在 `codex/` 分支通过 PR 交付; 不直接推送默认分支, 不自行合并 PR.
- `basic/` 统一存放 C++11 之前的能力; `advanced/cpp11` 到 `advanced/cpp26` 按文件实际所需的最高标准分类. 编译器选项不改变知识归属.
- 一个 CPP 只讲一个明确主题, 可直接独立编译运行; 只依赖标准库, 不引用项目文件, 其他 demo, 外部输入或第三方库. 包括元信息和空行在内不超过 200 行.
- 以代码, 少量中文注释, `assert` 为主; C++11 之后可用 `static_assert`. 不写配套长篇教程, 不通过打印观察结果. 不把求值所必需的操作放进 assert.
- 不执行未定义行为, 不断言未指定行为, 平台固定大小, 地址或优化效果; 错误用法可用一行不执行的注释标记.
- CPP 顶部的 `/* demo-meta ... */` JSON 是元信息唯一来源: id, title, standard, section, kind, tags, prerequisites, references. id 稳定, references 指向具体 cppreference 页面.
- `curriculum.json` 是基础目录及必备示例清单; 新增条目需同步它. `basic/README.md` 和 `index.json` 由元信息生成, 勿手工维护重复内容.
- 学习顺序和知识领域相互独立; 同一领域可跨基础与高级部分, 避免复制同一 demo.
- 修改后执行 `python3 tools/handbook.py index`, `python3 tools/handbook.py check`, `python3 -m unittest discover -s tests`, 并用 GCC 和 Clang 的严格标准模式运行所有受影响示例. 完整基础区交付时运行全部示例.
- 优先使用仓库技能 `.agents/skills/cpp-handbook-maintainer/SKILL.md` 处理后续学习与维护请求.
