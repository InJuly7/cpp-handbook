# 智能指针与所有权

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## 独占所有权, 共享所有权, 非拥有观察

```cpp
// unique_ptr 独占管理对象生命周期, 不能拷贝所有权. C++11 起.
std::unique_ptr<int> pointer_1(new int(3));
// 移动 unique_ptr 转移所有权, 转移后 pointer_1 为空.
std::unique_ptr<int> pointer_2 = std::move(pointer_1);
// release 交出原始指针并放弃所有权, 不销毁对象; 此处立即由另一拥有者接管.
std::unique_ptr<int> pointer_3(pointer_2.release());
// shared_ptr 共享所有权, 拷贝后两个指针属于同一所有权组.
auto pointer_4 = std::make_shared<int>(3);
auto pointer_5 = pointer_4;
// weak_ptr 是非拥有观察者, 不增加强引用计数, 不延长对象生命周期.
std::weak_ptr<int> pointer_6 = pointer_4;
// lock 尝试取得共享所有权; 对象已过期时返回空 shared_ptr.
auto pointer_7 = pointer_6.lock();
// reset 释放当前持有的所有权; 最后一个强拥有者释放后销毁所管理对象.
pointer_5.reset();
```

## 工厂函数, 数组, 删除器与从 this 共享所有权

```cpp
// make_unique 构造对象并返回独占拥有者. C++14 起.
auto pointer_1 = std::make_unique<int>(3);
// unique_ptr<T[]> 管理动态数组, 析构时使用数组删除形式. C++11 起.
std::unique_ptr<int[]> pointer_2(new int[3]());
// 自定义删除器决定如何释放资源; 删除器类型是 unique_ptr 类型的一部分.
auto object = [](int* parameter) { delete parameter; };
std::unique_ptr<int, decltype(object)> pointer_3(new int(3), object);
// enable_shared_from_this 允许成员函数复用已有共享所有权, 避免重复建立拥有者.
struct Type : std::enable_shared_from_this<Type> {
    std::shared_ptr<Type> function() { return shared_from_this(); }
};
// 必须先建立合适的共享所有权, 再调用这里的 function().
auto pointer_4 = std::make_shared<Type>();
auto pointer_5 = pointer_4->function();
```
