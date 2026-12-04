# 命名空间, 链接与预处理

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## namespace, using, extern, inline

```cpp
// 定义命名空间 scope_1, 在其中定义函数 function_1.
namespace scope_1 { int function_1(int parameter) { return parameter * 2; } }
// 将 scope_2 定义为 scope_1 的命名空间别名.
namespace scope_2 = scope_1;
// 用 using 声明将 scope_1::function_1 引入当前作用域.
using scope_1::function_1;
// 用 extern 声明 int 变量 variable_1.
extern int variable_1;
// 定义 inline 函数 function_2, 形参和返回类型均为 int.
inline int function_2(int parameter) { return parameter + 1; }
// 定义 inline constexpr int 变量 variable_2, 用 3 初始化它.
inline constexpr int variable_2 = 3;
// 用嵌套命名空间语法定义 scope_3::scope_4, 在其中定义 inline 函数 function_3.
namespace scope_3::scope_4 { inline int function_3() { return 1; } }
```

## 宏, 条件编译, 包含保护

```cpp
// 定义对象式宏 MACRO_1, 替换列表为 3.
#define MACRO_1 3
// 用 #if, #else 和 #endif 写条件编译指令, 条件为 MACRO_1 > 0.
#if MACRO_1 > 0
const int variable = 1;
#else
const int variable = 0;
#endif
// 取消宏定义.
#undef MACRO_1
// 用 #ifndef, #define 和 #endif 写包含保护, 宏名为 MACRO_2.
#ifndef MACRO_2
#define MACRO_2
struct Type { int member_1; int member_2; };
#endif
```
