# Lambda, 函数对象与调用包装

[返回总目录](../CPP_WORDING.md) | [通用名称约定](naming.md)

## 捕获列表, 值捕获, 引用捕获, mutable

```cpp
// 定义 int 变量 variable, 用 3 初始化它.
int variable = 3;
// 用 Lambda 表达式初始化闭包对象 object_1; [variable] 是捕获列表.
// 按值捕获 variable, 用 mutable 修饰 Lambda, 函数体返回 ++variable.
auto object_1 = [variable]() mutable { return ++variable; };
// 用按引用捕获 variable 的 Lambda 表达式初始化 object_2.
auto object_2 = [&variable] { ++variable; };
// 用空捕获列表的 Lambda 表达式初始化 object_3, 函数体返回 3.
auto object_3 = [] { return 3; };
// 用泛型 Lambda 初始化 object_4, 形参 parameter 用 auto 声明.
auto object_4 = [](auto parameter) { return parameter + parameter; };
// 用带初始化捕获的 Lambda 初始化 object_5, 以 make_unique<int>(3) 初始化捕获名 capture.
auto object_5 = [capture = std::make_unique<int>(3)] { return *capture; };
```

## 函数对象, std::function, std::bind, std::ref

```cpp
// 定义函数对象类型 Type, 为对象提供调用接口.
struct Type {
    // 定义 const 函数调用运算符 operator(), 形参和返回类型均为 int.
    int operator()(int parameter) const { return parameter * 2; }
};
// 定义调用包装器 object_1, 用 Type() 创建的函数对象初始化.
// 模板实参 int(int) 表示调用 object_1 时接收一个 int, 返回 int.
std::function<int(int)> object_1 = Type();
// 调用 std::bind, 将 3 和占位符 _1 绑定到 std::plus<int> 函数对象.
auto object_2 = std::bind(std::plus<int>(), 3, std::placeholders::_1);
int variable = 1;
// 调用 std::bind, 用 std::ref(variable) 引用包装器作为绑定实参.
auto object_3 = std::bind([](int& parameter) { ++parameter; }, std::ref(variable));
```
