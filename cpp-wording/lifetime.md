# 对象生命周期与资源管理

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## 构造, 析构, new, delete, RAII

```cpp
// 定义资源所有者 Type, 将资源释放绑定到对象析构.
struct Type {
    int* member;
    // 构造时分配并初始化资源, 对象开始管理这份资源.
    Type() : member(new int(3)) {}
    // 析构时释放资源; 这种将资源管理绑定到对象生命周期的方式称 RAII.
    ~Type() { delete member; }
    // 禁止拷贝资源所有者, 避免两个对象重复释放同一资源. C++11 起.
    Type(const Type&) = delete;
    Type& operator=(const Type&) = delete;
};
// 离开作用域时自动对象析构, 不需要手动调用析构函数.
void function() { Type object; }
```

## 动态数组与存储释放

```cpp
// new[] 分配动态数组, 此处值初始化各元素为 0.
int* pointer = new int[3]();
// 通过下标修改动态数组中的元素.
pointer[0] = 7;
// delete[] 销毁数组元素并释放存储; 与 new[] 配对.
delete[] pointer;
// 指针置空; 释放存储不会自动把所有指向该存储的指针置空.
pointer = nullptr;
```

## 拷贝构造, 拷贝赋值, 移动构造

```cpp
// 定义原字符串对象 object_1, 后面分别进行构造和赋值.
std::string object_1 = "cat";
// 用已有对象拷贝构造新对象 object_2, 两个字符串对象可独立修改.
std::string object_2(object_1);
std::string object_3;
// 拷贝赋值: 将值赋给已经存在的对象 object_3.
object_3 = object_1;
// 移动构造: 用右值表达式初始化新对象, 所选构造函数完成移动. C++11 起.
std::string object_4(std::move(object_1));
// 移后字符串仍有效, 具体内容不作假定; 此处重新赋值后继续使用.
object_1 = "new";
```

## 分配存储, 构造对象, 销毁对象

```cpp
// C++98 的 allocator 接口: 分配存储与构造对象是不同操作.
std::allocator<int> object;
// 分配可容纳一个 int 的原始存储, 此时还未构造 int 对象.
int* pointer = object.allocate(1);
// 在已分配的存储中构造对象.
object.construct(pointer, 3);
// 销毁对象, 再释放存储; 不把 destroy 与 deallocate 混称为同一步.
object.destroy(pointer);
object.deallocate(pointer, 1);
```
