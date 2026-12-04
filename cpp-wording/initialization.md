# 声明, 定义与初始化

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## 1. 给出初始值: `()`、`=`、`{}`

```cpp
// 先看初始化形式, 再看类型决定的初始化过程.
// 这里四个 int 对象的初始值都是 3; 换成其他类型, 不保证这些写法效果相同.
int variable_1(3);    // 用 3 直接初始化 variable_1.
int variable_2 = 3;   // 用 3 复制初始化 variable_2, 也称拷贝初始化.
int variable_3{3};    // 用 {3} 直接列表初始化 variable_3. C++11 起.
int variable_4 = {3}; // 用 {3} 复制列表初始化 variable_4. C++11 起.

// "复制初始化"是语法名称, 不意味着一定调用拷贝构造函数.
// 定义中的 = 用于初始化; 对已有对象使用 = 才是赋值.
variable_2 = 5;       // 给已有对象 variable_2 赋值为 5.
```

## 2. 没给出具体数值: 默认初始化与值初始化

```cpp
// 这里的例子均为函数内的普通局部 int 变量.
// 定义 int 类型的变量 variable_1, 对它进行默认初始化.
// 对这种局部 int, 默认初始化不执行实际的初始化操作, 不会自动得到 0.
int variable_1;
// int variable_2 = variable_1; // 错误用法: 读取尚未初始化的 int, 不能假定读到什么值.

// 先赋值, 再读取; 不要读取尚未初始化的值.
variable_1 = 3;              // 赋值不需要读取 variable_1 的旧值.
int variable_2 = variable_1; // 读取已赋值的 variable_1, 用确定的值 3 初始化 variable_2.

int variable_3{};       // 空列表使这个 int 进行值初始化, 得到 0. C++11 起.
int variable_4 = int(); // int() 值初始化得到 0, 再用于初始化 variable_4. C++03 起.

// 上述局部 int 的结论不能直接套用到静态存储期对象, 后者另有零初始化规则.
```

## 3. 换成类对象: 初始化时可以调用构造函数

```cpp
// 初始化形式与"调用构造函数"可以同时成立.
// std::string 是类类型, 以下四种写法都会调用构造函数, 得到内容为 "cat" 的字符串.
// 常用说法: 直接初始化 std::string 对象 object_1, 调用其构造函数.
std::string object_1("cat");    // 直接初始化.
std::string object_2 = "cat";   // 复制初始化.
std::string object_3{"cat"};    // 直接列表初始化. C++11 起.
std::string object_4 = {"cat"}; // 复制列表初始化. C++11 起.
```

```cpp
// int variable; 与 std::string object; 都属于默认初始化, 但类型不同, 结果不同.
std::string object_1;   // 默认初始化, 调用默认构造函数, 得到空字符串.
std::string object_2{}; // 此处空列表使对象进行值初始化, 调用默认构造函数, 得到空字符串. C++11 起.
// "默认构造函数"是构造函数的一类, 与"默认初始化"要分开称呼.
```

## 4. 看到"初始化列表": 先确认指的是什么

### 花括号包围的初始值列表: `{1, 2}`

```cpp
// {1, 2} 是花括号包围的初始值列表; 先看对象类型, 才能判断具体如何初始化.
// Type 是聚合类型; 并非所有 struct 都是聚合.
struct Type { int member_1; int member_2; };

// 常用说法: 用 {1, 2} 对 Type 对象进行聚合初始化.
// 按成员声明顺序, 两个成员分别初始化为 1 和 2. C++98 即可使用.
// C++11 起, 这种写法也属于复制列表初始化形式.
Type object_1 = {1, 2};
// 直接列表初始化形式, 对这个 Type 执行聚合初始化. C++11 起.
Type object_2{1, 2};
// 对这个聚合使用空列表, 两个 int 成员都初始化为 0. C++11 起.
Type object_3{};
```

### 接收 `std::initializer_list` 的构造函数

```cpp
// std::vector 是类类型, 这里使用 {} 会选择接收 std::initializer_list 的构造函数.
// 常用说法: 用元素列表 {3, 2} 构造 vector.
std::vector<int> container_1(3, 2); // 调用数量/值构造函数: 3 个元素, 每个都是 2.
std::vector<int> container_2{3, 2}; // 调用初始化列表构造函数: 两个元素, 分别是 3 和 2. C++11 起.
// {} 不保证与 () 等价, 也不表示一定执行聚合初始化.
```

### 构造函数的成员初始化列表: 冒号后面的部分

```cpp
struct Type {
    int member;
    // : member(parameter) 是成员初始化列表, 在进入构造函数体前初始化 member.
    // 最后的 {} 是构造函数体, 与花括号初始值列表, std::initializer_list 是不同概念.
    explicit Type(int parameter) : member(parameter) {}
};
Type object(3); // 直接初始化 object; 构造函数用 3 初始化其 member.
```

## 5. 补充查阅: 声明与定义

```cpp
// 下面是函数声明: 无形参, 返回 int; 不是定义一个值为 0 的 int 对象.
int function();

extern int variable; // 声明变量, 此处不定义对象.
int variable = 3;    // 定义变量, 并初始化为 3; 定义也是声明.

// 声明函数, 也称函数原型; 此处没有函数体.
int function(int parameter_1, int parameter_2);
// 定义函数, 函数体返回两个形参之和.
int function(int parameter_1, int parameter_2) { return parameter_1 + parameter_2; }
```
