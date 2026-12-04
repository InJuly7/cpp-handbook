# 声明, 定义与初始化

[返回总目录](../CPP_WORDING.md) | [通用名称约定](naming.md)

## 给出初始值: `()`, `=`, `{}`

```cpp
// 定义 int 类型的变量 variable_1, 用 3 对它进行直接初始化.
int variable_1(3);
// 定义 int 类型的变量 variable_2, 用 3 对它进行复制初始化, 也称拷贝初始化.
int variable_2 = 3;
// 定义 int 类型的变量 variable_3, 用 {3} 对它进行直接列表初始化.
int variable_3{3};
// 定义 int 类型的变量 variable_4, 用 {3} 对它进行复制列表初始化.
int variable_4 = {3};
// 将 5 赋给变量 variable_2.
variable_2 = 5;
```

## 默认初始化与值初始化

```cpp
// 定义 int 类型的变量 variable_1, 对它进行默认初始化.
int variable_1;
// 定义 int 类型的变量 variable_2, 用空列表对它进行值初始化.
int variable_2{};
// 对 int 进行值初始化, 用所得的值复制初始化 int 变量 variable_3.
int variable_3 = int();
```

## 类对象与构造函数

```cpp
// 定义 std::string 类型的对象 object_1, 用 "cat" 直接初始化它, 调用其构造函数.
std::string object_1("cat");
// 定义 std::string 类型的对象 object_2, 用 "cat" 复制初始化它.
std::string object_2 = "cat";
// 定义 std::string 类型的对象 object_3, 用 {"cat"} 直接列表初始化它.
std::string object_3{"cat"};
// 定义 std::string 类型的对象 object_4, 用 {"cat"} 复制列表初始化它.
std::string object_4 = {"cat"};
```

```cpp
// 定义 std::string 类型的对象 object_1, 默认初始化它, 调用默认构造函数.
std::string object_1;
// 定义 std::string 类型的对象 object_2, 用空列表对它进行值初始化.
std::string object_2{};
```

## 花括号初始值列表与聚合初始化

```cpp
// 定义结构体 Type, 声明两个 int 类型的数据成员 member_1 和 member_2.
struct Type { int member_1; int member_2; };
// 定义 Type 对象 object_1, 用初始值列表 {1, 2} 对它进行聚合初始化.
Type object_1 = {1, 2};
// 定义 Type 对象 object_2, 用 {1, 2} 直接列表初始化它, 执行聚合初始化.
Type object_2{1, 2};
// 定义 Type 对象 object_3, 用空列表对它进行聚合初始化.
Type object_3{};
```

## 调用初始化列表构造函数

```cpp
// 定义 vector<int> 对象 container_1, 用实参 3 和 2 调用数量/值构造函数.
std::vector<int> container_1(3, 2);
// 定义 vector<int> 对象 container_2, 用 {3, 2} 调用接收 std::initializer_list<int> 的构造函数.
std::vector<int> container_2{3, 2};
```

## 构造函数的成员初始化列表

```cpp
// 定义结构体 Type.
struct Type {
    // 声明 int 类型的数据成员 member.
    int member;
    // 定义 explicit 构造函数 Type, 形参 parameter 的类型是 int.
    // : member(parameter) 是成员初始化列表, 用 parameter 初始化 member; {} 是构造函数体.
    explicit Type(int parameter) : member(parameter) {}
};
// 定义 Type 对象 object, 用 3 直接初始化它.
Type object(3);
```

## 声明与定义

```cpp
// 声明函数 function, 无形参, 返回类型为 int.
int function();
// 声明 int 类型的变量 variable.
extern int variable;
// 定义 int 类型的变量 variable, 用 3 对它进行复制初始化.
int variable = 3;

// 声明函数 function, 两个形参的类型都是 int, 返回类型为 int.
int function(int parameter_1, int parameter_2);
// 定义函数 function, 返回 parameter_1 与 parameter_2 的和.
int function(int parameter_1, int parameter_2) { return parameter_1 + parameter_2; }
```
