# 继承与多态

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## 基类, 派生类, 虚函数, 重写, 抽象类

```cpp
// Type_1 是抽象基类: 含有纯虚函数, 不能直接创建 Type_1 对象.
struct Type_1 {
    virtual int function() const = 0;
    // 虚析构函数允许通过基类指针正确销毁派生对象.
    virtual ~Type_1() {}
};
// Type_2 公有继承 Type_1; Type_1 是基类, Type_2 是派生类.
// final 禁止继续从 Type_2 派生. C++11 起.
struct Type_2 final : public Type_1 {
    // 重写基类虚函数; override 检查重写关系, const 等限定也须匹配.
    int function() const override { return 7; }
};
Type_2 object;
// 基类引用绑定到派生对象, 保留其动态类型.
Type_1& reference = object;
// 通过基类接口进行虚调用, 动态分派到 Type_2::function.
int variable = reference.function();
```

## 向下转换, 类型查询, 切片与隐藏

```cpp
// 定义多态基类 Type_1, 用虚析构函数建立多态类型.
struct Type_1 { virtual ~Type_1() {} };
struct Type_2 : Type_1 {};
Type_2 object_1;
Type_1& reference = object_1;
// dynamic_cast 尝试向下转换, 成功时得到指向 Type_2 子对象的指针.
// 指针形式转换失败时返回空指针; 引用形式失败时抛出 std::bad_cast.
Type_2* pointer = dynamic_cast<Type_2*>(&reference);
// typeid 查询这个多态对象的动态类型.
bool variable = typeid(reference) == typeid(Type_2);
// 按值复制基类部分, 发生对象切片; object_2 本身是 Type_1 对象.
Type_1 object_2 = object_1;
// 非虚同名成员的选择由静态类型决定, 称名字隐藏; 不称虚函数重写.
```
