# 移动语义与完美转发

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## std::move, std::forward, 转发引用, 引用折叠

```cpp
// T 由实参推导, T&& 在这里是转发引用. C++11 起.
// const T&& 和已确定类型的 int&& 不是转发引用.
template <class T>
void function(std::vector<std::string>& parameter_1, T&& parameter_2) {
    // std::forward<T> 保留调用方实参的值类别, 称完美转发.
    // 左值仍按左值转发, 右值仍按右值转发.
    parameter_1.emplace_back(std::forward<T>(parameter_2));
}
// 引用折叠: 组合中出现左值引用时折叠为左值引用.
using Alias_1 = int&;
using Alias_2 = Alias_1&&;
static_assert(std::is_same<Alias_2, int&>::value, "reference collapsing");
```

## 按值接收后移动, 移动回退, 拷贝消除

```cpp
// 按值形参先独立构造, 最后一次使用时移动到容器. C++11 起.
// 左值实参通常拷贝构造形参; 不笼统断言每次传值都发生拷贝.
void function_1(std::vector<std::string>& parameter_1, std::string parameter_2) {
    parameter_1.push_back(std::move(parameter_2));
}
// std::move 不保证调用移动构造: const 对象或缺少移动接口时可能选择拷贝.
const std::string object_1 = "cat";
std::string object_2(std::move(object_1));
// C++17 起, 同类型纯右值直接构造结果对象, 不需要拷贝或移动.
std::string function_2() { return std::string("cat"); }
```
