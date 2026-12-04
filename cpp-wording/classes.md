# 结构体, 类与成员

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## 类类型, 实例, 数据成员, 成员函数

```cpp
// 用 struct 定义类类型 Type.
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
// 用 class 定义类 Type, 在类中写出访问说明符.
class Type {
private:
    // 私有数据成员, 也可说"具有 private 权限的成员".
    int member_1;
protected:
    // 声明 protected int 数据成员 member_2, 也称受保护成员.
    int member_2;
public:
    // 在 public 访问区定义构造函数和成员函数, 声明友元函数.
    // Type() 是无形参的公有构造函数.
    Type() : member_1(0), member_2(1) {}
    void function_1() { member_1 += member_2; }
    // 声明非成员函数 function_2, 并将它声明为 Type 的友元.
    friend int function_2(const Type& parameter);
};
```

## 构造函数, 初始化列表, this, const, mutable

```cpp
// 定义类 Type, 声明两个 int 数据成员.
class Type {
    int member_1;
    // 声明 mutable int 数据成员 member_2.
    mutable int member_2;
public:
    // 定义 explicit 构造函数, 在成员初始化列表中用 parameter 初始化 member_1, 用 0 初始化 member_2.
    explicit Type(int parameter) : member_1(parameter), member_2(0) {}
    // 定义 const 成员函数 function_1, 返回类型为 int.
    int function_1() const { ++member_2; return member_1; }
    Type& function_2() {
        // this 指向当前对象; *this 表示当前对象.
        // 用 this-> 访问当前对象的 member_1, 对它作前置自增.
        ++this->member_1;
        // 返回当前对象的左值引用.
        return *this;
    }
};
```

## 静态成员与类外定义

```cpp
// 定义类 Type, 声明静态数据成员和静态成员函数.
class Type {
public:
    // 声明 int 类型的静态数据成员 member.
    static int member;
    // 声明无形参且返回 int 的静态成员函数 function.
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
// 定义结构体 Type_2, 在其中定义 explicit bool 类型转换函数.
struct Type_2 {
    bool member_3;
    explicit operator bool() const { return member_3; }
};
```

## 默认, 删除, 委托与继承构造函数

```cpp
// 定义基类 Type_1 及其公有派生类 Type_2.
struct Type_1 {
    explicit Type_1(int) {}
};
struct Type_2 : Type_1 {
    // 继承基类构造函数.
    using Type_1::Type_1;
    // 定义委托构造函数 Type_2(), 委托给接收 int 的 Type_2 构造函数.
    Type_2() : Type_2(0) {}
    // 将拷贝构造函数显式预置为默认实现, 也称显式默认化.
    Type_2(const Type_2&) = default;
    // 将拷贝赋值运算符定义为删除的函数.
    Type_2& operator=(const Type_2&) = delete;
    // 声明 int 数据成员 member, 将 0 写作默认成员初始化器.
    int member = 0;
};
```
