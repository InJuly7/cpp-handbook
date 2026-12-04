# 声明, 定义与初始化

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

先看变量定义的写法, 再看类型决定的初始化过程. "直接初始化 / 复制初始化 / 列表初始化"描述初始化形式; "调用构造函数"描述类对象如何完成初始化, 两者可以同时成立.

## 1. 给出初始值: (), = 和 {} 怎么叫

先用同一个 int 值对照写法, 避免把类型差异混进来.

| 写法 | 准确名称 | 常用说法 |
| --- | --- | --- |
| `int variable(3);` | 直接初始化 | 用 3 直接初始化 variable |
| `int variable = 3;` | 复制初始化, 也称拷贝初始化 | 用 3 复制初始化 variable |
| `int variable{3};` | 直接列表初始化 | 用 {3} 直接列表初始化 variable |
| `int variable = {3};` | 复制列表初始化 | 用 {3} 复制列表初始化 variable |

后两种列表初始化形式从 C++11 起可用. 这里四个 int 对象的初始值都是 3, 但不同类型不保证这些写法效果相同.

"复制初始化"是语法名称, 不意味着一定调用拷贝构造函数. 定义中的 `=` 用于初始化; 对已有对象使用 `=` 才是赋值:

```cpp
int variable = 3; // 定义对象, 复制初始化为 3.
variable = 5;     // 对已有对象赋值为 5.
```

## 2. 没给出具体数值: 默认初始化与值初始化

这里的例子均为函数内的普通局部 int 变量.

| 写法 | 初始化过程 | 能否直接读取 |
| --- | --- | --- |
| `int variable;` | 默认初始化; 对这个 int 不执行初始化 | 先赋值再读取 |
| `int variable{};` | 空列表使这个 int 进行值初始化, 得到 0; C++11 起 | 可以, 值为 0 |
| `int variable = int();` | `int()` 值初始化得到 0, 再用于初始化 variable; C++03 起 | 可以, 值为 0 |

**默认初始化不等于"给一个默认值", 也不叫"默认值初始化".** 对上述局部 int, 不会自动得到 0. 静态存储期对象另有零初始化规则, 不套用这里的结论.

```cpp
int variable;  // 定义对象, 默认初始化; 此时不要读取它.
variable = 3; // 先赋值, 此后可以读取.
```

注意: `int function();` 是函数声明, 表示无形参且返回 int, 不是定义一个值为 0 的 int 对象.

## 3. 换成类对象: 初始化时可以调用构造函数

仍然按第 1 节的写法命名. 下面的 std::string 是类类型, 这四种写法都会调用构造函数, 得到内容为 "cat" 的字符串:

```cpp
std::string object_1("cat");    // 直接初始化.
std::string object_2 = "cat";   // 复制初始化.
std::string object_3{"cat"};    // 直接列表初始化. C++11 起.
std::string object_4 = {"cat"}; // 复制列表初始化. C++11 起.
```

常用说法: "直接初始化 std::string 对象 object_1, 调用其构造函数". 对这几个例子, "调用构造函数"可以补充在各自的初始化形式后面.

```cpp
std::string object_1;   // 默认初始化, 调用默认构造函数, 得到空字符串.
std::string object_2{}; // 此处空列表使对象进行值初始化, 调用默认构造函数, 得到空字符串. C++11 起.
```

所以 `int variable;` 与 `std::string object;` 都属于默认初始化, 但类型不同, 结果不同. "默认构造函数"是构造函数的一类, 与"默认初始化"也要分开称呼.

## 4. 看到"初始化列表": 先确认指的是什么

### 花括号包围的初始值列表: {1, 2}

`{1, 2}` 是花括号包围的初始值列表. 先看被初始化对象的类型, 才能判断具体如何初始化.

```cpp
// Type 是聚合类型; 并非所有 struct 都是聚合.
struct Type { int member_1; int member_2; };

// 聚合初始化: 按成员声明顺序, 两个成员分别初始化为 1 和 2. C++98 即可使用.
Type object_1 = {1, 2};
// 直接列表初始化形式, 对这个 Type 执行聚合初始化. C++11 起.
Type object_2{1, 2};
// 对这个聚合使用空列表, 两个 int 成员都初始化为 0. C++11 起.
Type object_3{};
```

常用说法: "用 {1, 2} 对 Type 对象进行聚合初始化". 聚合初始化说明成员如何初始化; C++11 起, `object_1` 和 `object_2` 又分别属于复制列表初始化和直接列表初始化形式.

### 接收 std::initializer_list 的构造函数

std::vector 是类类型, 这里用 `{}` 会选择接收 std::initializer_list 的构造函数, 与上面的聚合初始化不同:

```cpp
std::vector<int> container_1(3, 2); // 调用数量/值构造函数: 3 个元素, 每个都是 2.
std::vector<int> container_2{3, 2}; // 调用初始化列表构造函数: 两个元素, 分别是 3 和 2. C++11 起.
```

常用说法: "用元素列表 {3, 2} 构造 vector". `{}` 不保证与 `()` 等价, 也不表示一定执行聚合初始化.

### 构造函数的成员初始化列表: 冒号后面的部分

```cpp
struct Type {
    int member;
    // : member(parameter) 是成员初始化列表, 在进入构造函数体前初始化 member.
    explicit Type(int parameter) : member(parameter) {}
};
Type object(3); // 直接初始化 object; 构造函数用 3 初始化其 member.
```

这里的"成员初始化列表"指 `: member(parameter)`, 最后的 `{}` 是构造函数体. 它与花括号初始值列表、std::initializer_list 是不同概念.

## 5. 补充查阅: 声明与定义

```cpp
extern int variable; // 声明变量, 此处不定义对象.
int variable = 3;    // 定义变量, 并初始化为 3; 定义也是声明.

// 声明函数, 也称函数原型; 此处没有函数体.
int function(int parameter_1, int parameter_2);
// 定义函数, 函数体返回两个形参之和.
int function(int parameter_1, int parameter_2) { return parameter_1 + parameter_2; }
```

术语核对: [初始化总览](https://en.cppreference.com/w/cpp/language/initialization.html), [默认初始化](https://en.cppreference.com/w/cpp/language/default_initialization.html), [列表初始化](https://en.cppreference.com/w/cpp/language/list_initialization.html), [构造函数与成员初始化列表](https://en.cppreference.com/w/cpp/language/constructor.html).
