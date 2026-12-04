# Lambda, 函数对象与调用包装

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## 捕获列表, 值捕获, 引用捕获, mutable

```cpp
// 定义外部变量 variable, 用于对照值捕获和引用捕获.
int variable = 3;
// Lambda 表达式创建闭包对象; [] 是捕获列表. C++11 起.
// 按值捕获 variable, 闭包保存独立副本; mutable 允许修改该副本.
auto object_1 = [variable]() mutable { return ++variable; };
// 按引用捕获 variable, 修改的是外部对象; 调用时须保证外部对象仍存活.
auto object_2 = [&variable] { ++variable; };
// 空捕获列表: 不捕获局部变量; 静态存储期对象可以通过名字访问.
auto object_3 = [] { return 3; };
// 泛型 Lambda 的 auto 形参由调用实参推导. C++14 起.
auto object_4 = [](auto parameter) { return parameter + parameter; };
// 初始化捕获: 用表达式初始化闭包中保存的状态. C++14 起.
auto object_5 = [capture = std::make_unique<int>(3)] { return *capture; };
```

## 函数对象, std::function, std::bind, std::ref

```cpp
// 定义函数对象类型 Type, 为对象提供调用接口.
struct Type {
    // 重载函数调用运算符, 使类对象可以像函数一样调用, 称函数对象或仿函数.
    int operator()(int parameter) const { return parameter * 2; }
};
// std::function 包装可调用对象; 模板实参 int(int) 描述调用签名. C++11 起.
std::function<int(int)> object_1 = Type();
// bind 绑定实参, _1 表示将来调用时的第一个实参. C++11 起.
auto object_2 = std::bind(std::plus<int>(), 3, std::placeholders::_1);
int variable = 1;
// std::ref 创建引用包装器, 使 bind 保存引用语义, 而非普通值副本.
auto object_3 = std::bind([](int& parameter) { ++parameter; }, std::ref(variable));
```
