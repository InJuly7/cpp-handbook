# 智能指针与所有权

[返回总目录](../CPP_WORDING.md) | [通用名称约定](naming.md)

## 独占所有权, 共享所有权, 非拥有观察

```cpp
// 定义独占所有权智能指针 pointer_1, 管理由 new int(3) 创建的对象.
std::unique_ptr<int> pointer_1(new int(3));
// 用 std::move(pointer_1) 移动构造 unique_ptr<int> 对象 pointer_2.
std::unique_ptr<int> pointer_2 = std::move(pointer_1);
// 调用 pointer_2.release(), 用返回的原始指针初始化 unique_ptr<int> 对象 pointer_3.
std::unique_ptr<int> pointer_3(pointer_2.release());
// 调用 make_shared<int>(3) 创建共享所有权智能指针 pointer_4, 再用它初始化 pointer_5.
auto pointer_4 = std::make_shared<int>(3);
auto pointer_5 = pointer_4;
// 定义 weak_ptr<int> 对象 pointer_6, 用 shared_ptr 对象 pointer_4 初始化它.
std::weak_ptr<int> pointer_6 = pointer_4;
// 调用 pointer_6.lock(), 用返回的 shared_ptr<int> 初始化 pointer_7.
auto pointer_7 = pointer_6.lock();
// 调用 pointer_5.reset(), 重置这个 shared_ptr.
pointer_5.reset();
```

## 工厂函数, 数组, 删除器与从 this 共享所有权

```cpp
// 调用 make_unique<int>(3), 用返回的 unique_ptr<int> 初始化 pointer_1.
auto pointer_1 = std::make_unique<int>(3);
// 定义管理 int 动态数组的 unique_ptr<int[]> 对象 pointer_2, 用 new int[3]() 初始化它.
std::unique_ptr<int[]> pointer_2(new int[3]());
// 用 Lambda 删除器初始化 object, 将 decltype(object) 指定为 unique_ptr 的删除器类型.
auto object = [](int* parameter) { delete parameter; };
std::unique_ptr<int, decltype(object)> pointer_3(new int(3), object);
// 定义结构体 Type, 继承 enable_shared_from_this<Type>, 成员函数返回 shared_from_this().
struct Type : std::enable_shared_from_this<Type> {
    std::shared_ptr<Type> function() { return shared_from_this(); }
};
// 调用 make_shared<Type>() 初始化 pointer_4, 再通过它调用 function, 用返回值初始化 pointer_5.
auto pointer_4 = std::make_shared<Type>();
auto pointer_5 = pointer_4->function();
```
