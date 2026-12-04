# 编译期求值与异常说明

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## constexpr, static_assert, noexcept

```cpp
// constexpr 函数可用于常量求值, 也可接收运行期实参. C++11 起.
constexpr int function_1(int parameter) { return parameter * parameter; }
// constexpr 变量要求常量表达式初始化; const 不总意味着编译期常量.
constexpr int variable_1 = function_1(3);
// 静态断言, 也称编译期断言; 条件不成立时编译失败.
static_assert(variable_1 == 9, "variable_1 is nine");
// noexcept 声明函数不允许异常逃出; 若异常逃出会调用 terminate.
int function_2() noexcept { return 3; }
// noexcept 表达式查询表达式是否不抛出, 不执行 function_2().
constexpr bool variable_2 = noexcept(function_2());
```

## sizeof, alignof, alignas, 未求值上下文

```cpp
// 定义 int 对象 variable_1, 用于说明未求值操作数不会执行递增.
int variable_1 = 3;
// sizeof 查询所占字节数, 这里不会执行 ++variable_1.
std::size_t variable_2 = sizeof(++variable_1);
// alignas 指定对齐要求, alignof 查询对齐要求. C++11 起.
alignas(double) unsigned char array[sizeof(double)];
std::size_t variable_3 = alignof(double);
// declval 只用于未求值上下文, 构造用于类型查询的表达式. C++11 起.
// 这里不创建 string 对象, 也不执行 size().
using Alias = decltype(std::declval<const std::string&>().size());
```
