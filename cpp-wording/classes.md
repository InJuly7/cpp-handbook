# 结构体, 类与成员

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## 类类型, 实例, 数据成员, 成员函数

```cpp
// 定义结构体 Type; struct 定义的也是类类型.
struct Type {
    // member_1 是数据成员, 也称成员变量; "属性"是常见口语说法.
    int member_1;
    int member_2;
    // function 是成员函数; "方法"是常见口语说法.
    void function() { member_1 = 0; member_2 = 0; }
};
// object 是 Type 类型的对象, 也可说"Type 实例"或"类对象".
Type object = {1, 2};
// 通过对象访问数据成员, 调用成员函数.
object.member_1 = 3;
object.function();
```

## public, private, protected, friend

```cpp
// class 的成员默认私有; struct 的成员默认公有.
class Type {
private:
    // 私有数据成员, 也可说"具有 private 权限的成员".
    // 类外普通代码不能直接访问; 该类的成员和友元可以访问.
    int member_1;
protected:
    // 受保护成员, 也称 protected 成员; 派生类访问仍受具体访问规则限制.
    int member_2;
public:
    // public: 是访问说明符; 后续成员具有公有访问权限, 直到下一个标签或类结束.
    // 公有成员函数, 也可说"公开接口"或"public 成员函数".
    Type() : member_1(0), member_2(1) {}
    void function_1() { member_1 += member_2; }
    // 将非成员函数 function_2 声明为友元, 授予访问私有成员的权限.
    friend int function_2(const Type& parameter);
};
```

## 构造函数, 初始化列表, this, const, mutable

```cpp
// 定义 Type 类, 用构造函数建立对象的初始状态.
class Type {
    int member_1;
    // mutable 数据成员允许在 const 成员函数中修改, 可用于辅助缓存或统计.
    mutable int member_2;
public:
    // 显式构造函数; 成员初始化列表用形参 parameter 初始化 member_1.
    // 这是初始化, 不是进入函数体后再赋值.
    explicit Type(int parameter) : member_1(parameter), member_2(0) {}
    // const 成员函数, 常称只读接口; 不能通过 this 修改普通非静态数据成员.
    int function_1() const { ++member_2; return member_1; }
    Type& function_2() {
        // this 指向当前对象; *this 表示当前对象.
        ++this->member_1;
        // 返回当前对象的引用, 支持链式调用.
        return *this;
    }
};
```

## 静态成员与类外定义

```cpp
// 定义 Type 类, 用静态成员保存所有对象共享的状态.
class Type {
public:
    // 静态数据成员, 所有 Type 对象共享; 不属于某个对象的独立状态.
    static int member;
    // 静态成员函数没有 this 指针.
    static int function();
};
// 类外定义静态数据成员.
int Type::member = 0;
// 用作用域限定符 :: 在类外定义成员函数.
int Type::function() { return member; }
```

## 运算符重载与类型转换函数

```cpp
// 定义 Type_1 类型, 接着为它提供非成员运算符重载.
struct Type_1 { int member_1; int member_2; };
// 重载 operator+, 定义两个 Type_1 对象相加的含义.
// parameter_1, parameter_2 是 const Type_1 左值引用, 分别绑定到参与相加的对象.
Type_1 operator+(const Type_1& parameter_1, const Type_1& parameter_2) {
    Type_1 object = {parameter_1.member_1 + parameter_2.member_1, parameter_1.member_2 + parameter_2.member_2};
    return object;
}
// 显式 bool 转换函数, 可用于 if 等条件上下文. C++11 起.
struct Type_2 {
    bool member_3;
    explicit operator bool() const { return member_3; }
};
```

## 默认, 删除, 委托与继承构造函数

```cpp
// 以下写法从 C++11 起使用.
struct Type_1 {
    explicit Type_1(int) {}
};
struct Type_2 : Type_1 {
    // 继承基类构造函数.
    using Type_1::Type_1;
    // 委托构造函数: 先由同类的目标构造函数完成初始化.
    Type_2() : Type_2(0) {}
    // 显式默认拷贝构造, 请求编译器生成默认实现.
    Type_2(const Type_2&) = default;
    // 删除拷贝赋值, 禁止使用该操作.
    Type_2& operator=(const Type_2&) = delete;
    // 默认成员初始化器, 提供构造时使用的默认初值.
    int member = 0;
};
```
