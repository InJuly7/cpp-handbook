# 继承与多态

[返回总目录](../CPP_WORDING.md) | [通用名称约定](naming.md)

## 基类, 派生类, 虚函数, 重写, 抽象类

```cpp
// 定义抽象基类 Type_1, 在其中声明纯虚函数 function.
struct Type_1 {
    virtual int function() const = 0;
    // 定义虚析构函数 ~Type_1, 函数体为空.
    virtual ~Type_1() {}
};
// Type_2 公有继承 Type_1; Type_1 是基类, Type_2 是派生类.
// 用 final 类说明符声明 Type_2.
struct Type_2 final : public Type_1 {
    // 定义 const 成员函数 function, 用 override 指明它重写基类虚函数.
    int function() const override { return 7; }
};
Type_2 object;
// 定义 Type_1 左值引用 reference, 绑定到派生类对象 object.
Type_1& reference = object;
// 通过基类引用 reference 调用虚函数 function, 用返回值初始化 variable.
int variable = reference.function();
```

## 纯虚析构函数的声明与定义

```cpp
struct Type_1 {
    // 声明 Type_1 的纯虚析构函数 ~Type_1.
    virtual ~Type_1() = 0;
};
// 在类外定义 Type_1 的析构函数 ~Type_1, 函数体为空.
Type_1::~Type_1() {}
```

## 向下转换, 类型查询与切片

```cpp
// 定义多态基类 Type_1, 在其中定义虚析构函数.
struct Type_1 { virtual ~Type_1() {} };
struct Type_2 : Type_1 {};
Type_2 object_1;
Type_1& reference = object_1;
// 用 dynamic_cast 将基类指针 &reference 向下转换为 Type_2 指针, 初始化 pointer.
Type_2* pointer = dynamic_cast<Type_2*>(&reference);
// typeid 查询这个多态对象的动态类型.
bool variable = typeid(reference) == typeid(Type_2);
// 定义基类对象 object_2, 用派生类对象 object_1 对它进行复制初始化.
Type_1 object_2 = object_1;
```
