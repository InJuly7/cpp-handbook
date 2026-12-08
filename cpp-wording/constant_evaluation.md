# 编译期求值与异常说明

[返回总目录](../CPP_WORDING.md) | [通用名称约定](naming.md)

## constexpr, static_assert, noexcept

```cpp
// 定义 constexpr 函数 function_1, 形参和返回类型均为 int.
constexpr int function_1(int parameter) { return parameter * parameter; }
// 定义 constexpr int 变量 variable_1, 用 function_1(3) 初始化它.
constexpr int variable_1 = function_1(3);
// 写出静态断言, 条件为 variable_1 == 9, 诊断消息为 "variable_1 is nine".
static_assert(variable_1 == 9, "variable_1 is nine");
// 定义带 noexcept 异常说明的函数 function_2, 无形参, 返回 int.
int function_2() noexcept { return 3; }
// 用 noexcept 表达式查询 function_2() 的不抛出性质, 初始化 constexpr bool 变量 variable_2.
constexpr bool variable_2 = noexcept(function_2());
```

## sizeof, alignof, alignas, 未求值上下文

```cpp
// 定义 int 变量 variable_1, 用 3 初始化它.
int variable_1 = 3;
// 用 sizeof 查询表达式 ++variable_1 的类型大小, 初始化 std::size_t 变量 variable_2.
std::size_t variable_2 = sizeof(++variable_1);
// 定义 unsigned char 数组 array, 用 alignas(double) 指定对齐要求, 用 sizeof(double) 指定元素个数.
alignas(double) unsigned char array[sizeof(double)];
// 用 alignof(double) 查询 double 的对齐要求, 初始化 variable_3.
std::size_t variable_3 = alignof(double);
// 用 sizeof 查询类型 char 的大小, 初始化 std::size_t 变量 variable_4.
std::size_t variable_4 = sizeof(char);
// 用 decltype 获取 std::declval<const std::string&>().size() 的类型, 定义类型别名 Alias.
using Alias = decltype(std::declval<const std::string&>().size());
```

## 用户自定义字面量

```cpp
// 定义用户自定义字面量运算符 operator"" _minutes, 形参和返回类型是 unsigned long long.
constexpr unsigned long long operator"" _minutes(unsigned long long parameter) { return parameter * 60; }
// 用用户自定义字面量 3_minutes 初始化 constexpr 变量 variable.
constexpr unsigned long long variable = 3_minutes;
```
