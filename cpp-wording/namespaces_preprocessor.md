# 命名空间, 链接与预处理

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## namespace, using, extern, inline

```cpp
// 定义命名空间, 用限定名 scope_1::function_1 访问其中成员.
namespace scope_1 { int function_1(int parameter) { return parameter * 2; } }
// 定义命名空间别名.
namespace scope_2 = scope_1;
// using 声明将指定名字引入当前作用域, 不是定义新函数.
using scope_1::function_1;
// extern 声明在别处定义的对象.
extern int variable_1;
// inline 函数允许满足规则的定义出现在多个翻译单元, 不保证内联展开.
inline int function_2(int parameter) { return parameter + 1; }
// inline 变量. C++17 起.
inline constexpr int variable_2 = 3;
// 嵌套命名空间简写. C++17 起.
namespace scope_3::scope_4 { inline int function_3() { return 1; } }
```

## 宏, 条件编译, 包含保护

```cpp
// 对象式宏, 预处理时用替换列表替换宏名.
#define MACRO_1 3
// 条件编译, 由预处理器选择保留哪部分代码.
#if MACRO_1 > 0
const int variable = 1;
#else
const int variable = 0;
#endif
// 取消宏定义.
#undef MACRO_1
// 包含保护: 同一翻译单元内再次处理该保护块时跳过声明内容.
#ifndef MACRO_2
#define MACRO_2
struct Type { int member_1; int member_2; };
#endif
```
