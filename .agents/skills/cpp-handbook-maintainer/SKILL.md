---
name: cpp-handbook-maintainer
description: 为 cpp-handbook 新增或维护独立 C++ demo, 通过 PR 交付. 用于学习特性, 理解概念和整理示例.
---

# C++ handbook 维护

1. 读取仓库 `AGENTS.md`, `curriculum.json` 和相关 demo. 按本次学习问题选一个明确主题, 查阅具体 cppreference 页面确认引入版本.

2. 按文件实际所需的最高标准分类, 同步目录和 `standard` 元信息:
   - C++11 前的变量, 运算, 循环, 指针, 结构体, 类及标准库能力放 `basic/`.
   - C++11 起的特性放 `advanced/cpp11`, `cpp14`, `cpp17`, `cpp20`, `cpp23` 或 `cpp26`. 例如智能指针和 Lambda 从 C++11 开始, `make_unique` 需要 C++14.
   - 编译器选项不改变知识归属. 不为迁就编译器改标版本.

3. 编写独立 CPP, 以代码和少量中文注释展示知识, 不写配套文字教程. 标点, 空格和代码符号一律使用半角形式, 中文文字保留.
   - 每个文件可直接独立编译运行, 只依赖标准库头文件, 不引用项目文件, 其他 demo, 第三方库或外部输入.
   - 包括元信息, 注释和空行在内不超过 200 行. 超出时拆成各自独立的主题.
   - 用 `assert` 验证结果, C++11 起也可用 `static_assert`. 不靠 `printf`, `cout` 等打印观察结果. 必需操作先执行, 再断言结果.
   - 不执行未定义行为, 不断言未指定行为, 平台固定大小, 地址或优化效果. 错误用法只用不执行的简短注释标记.

4. 沿用顶部 `/* demo-meta ... */` JSON: `id`, `title`, `standard`, `section`, `kind`, `tags`, `prerequisites`, `references`. id 使用 `basic.<section>.<filename>` 或 `advanced.<section>.<filename>`, 保持稳定. 前置知识只影响阅读顺序. references 指向实际查阅的具体 cppreference 页面. 新增基础条目同步 `curriculum.json`, 用工具生成 `basic/README.md` 和 `index.json`.

5. 验证后通过 `codex/` 分支向 `https://github.com/InJuly7/cpp-handbook` 提交 PR. 任何新增 CPP 的请求都走此流程, 包括学习特性, 理解概念和整理示例; 修改或移动 demo 也一样. 不直接推送默认分支, 不自行合并 PR.
   - 执行 `python3 tools/handbook.py index`, `python3 tools/handbook.py check`, `python3 -m unittest discover -s tests`.
   - 用 GCC 和 Clang 的对应严格标准模式编译并运行所有受影响示例, 不定义 `NDEBUG`. 完整基础区交付时运行全部示例.
   - 工具, 文件或编译器支持缺失时报告具体阻碍, 不把跳过写成通过. 无远端或权限时保留本地分支, 不绕过 PR.
   - 交付只给 PR 链接, 主题, 标准和实际验证结果, 不附长篇解释.
