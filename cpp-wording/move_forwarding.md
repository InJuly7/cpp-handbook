# 移动语义与完美转发

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## std::move, std::forward, 转发引用, 引用折叠

```cpp
// T 由实参推导, T&& 在这里是转发引用. C++11 起.
template <class T>
void function(std::vector<std::string>& parameter_1, T&& parameter_2) {
    // 调用 parameter_1 的 emplace_back, 用 std::forward<T> 完美转发 parameter_2.
    parameter_1.emplace_back(std::forward<T>(parameter_2));
}
// 定义 int 左值引用的类型别名 Alias_1; Alias_1&& 经引用折叠得到 int&.
using Alias_1 = int&;
using Alias_2 = Alias_1&&;
static_assert(std::is_same<Alias_2, int&>::value, "reference collapsing");
```

## 按值形参, std::move 与返回表达式

```cpp
// 定义函数 function_1, 形参 parameter_1 是 vector 左值引用, parameter_2 是 std::string 值形参.
void function_1(std::vector<std::string>& parameter_1, std::string parameter_2) {
    // 调用 parameter_1.push_back, 传入 std::move(parameter_2).
    parameter_1.push_back(std::move(parameter_2));
}
// 定义 const std::string 对象 object_1, 用 "cat" 初始化它.
const std::string object_1 = "cat";
// 定义 std::string 对象 object_2, 用 std::move(object_1) 直接初始化它.
std::string object_2(std::move(object_1));
// 定义函数 function_2, 返回类型为 std::string, 返回表达式为 std::string("cat").
std::string function_2() { return std::string("cat"); }
```
