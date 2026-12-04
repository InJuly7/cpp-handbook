# 对象生命周期与资源管理

[返回总目录](../CPP_WORDING.md) | [通用名称约定](naming.md)

## 构造, 析构, new, delete, RAII

```cpp
// 定义采用 RAII 方式管理动态 int 对象的结构体 Type.
struct Type {
    int* member;
    // 定义默认构造函数, 用 new int(3) 初始化指针数据成员 member.
    Type() : member(new int(3)) {}
    // 定义析构函数, 对 member 使用 delete 表达式.
    ~Type() { delete member; }
    // 将拷贝构造函数和拷贝赋值运算符定义为删除的函数.
    Type(const Type&) = delete;
    Type& operator=(const Type&) = delete;
};
// 定义函数 function, 在函数体中默认初始化局部 Type 对象 object.
void function() { Type object; }
```

## 动态数组与存储释放

```cpp
// 用 new[] 创建含 3 个 int 元素的动态数组, 对元素进行值初始化, 用所得指针初始化 pointer.
int* pointer = new int[3]();
// 通过下标修改动态数组中的元素.
pointer[0] = 7;
// 对 pointer 使用数组 delete 表达式, 销毁动态数组并释放存储.
delete[] pointer;
// 将空指针字面量 nullptr 赋给 pointer.
pointer = nullptr;
```

## 拷贝构造, 拷贝赋值, 移动构造

```cpp
// 定义 std::string 对象 object_1, 用 "cat" 复制初始化它.
std::string object_1 = "cat";
// 用 object_1 拷贝构造 std::string 对象 object_2.
std::string object_2(object_1);
std::string object_3;
// 拷贝赋值: 将值赋给已经存在的对象 object_3.
object_3 = object_1;
// 用 std::move(object_1) 移动构造 std::string 对象 object_4.
std::string object_4(std::move(object_1));
// 将字符串字面量 "new" 赋给 object_1.
object_1 = "new";
```

## 分配存储, 构造对象, 销毁对象

```cpp
// 定义 std::allocator<int> 对象 object; 本段使用其 C++98 接口.
std::allocator<int> object;
// 调用 allocate(1) 分配存储, 用返回值初始化 int 指针 pointer.
int* pointer = object.allocate(1);
// 在已分配的存储中构造对象.
object.construct(pointer, 3);
// 调用 destroy 销毁所指对象, 再调用 deallocate 释放存储.
object.destroy(pointer);
object.deallocate(pointer, 1);
```
