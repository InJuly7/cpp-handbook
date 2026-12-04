# 声明, 定义与初始化

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## 声明与定义

```cpp
// 声明变量 variable, 此处不定义对象.
extern int variable;
// 定义变量 variable, 并初始化为 3; 定义也是声明.
int variable = 3;

// 声明函数 function, 也称函数原型; 此处没有函数体.
int function(int parameter_1, int parameter_2);
// 定义函数 function, 函数体返回两个形参之和.
int function(int parameter_1, int parameter_2) { return parameter_1 + parameter_2; }
```

## 初始化与赋值

```cpp
// 用 3 复制初始化 variable_1, 也称拷贝初始化.
// "复制初始化"是语法名称, 不意味着一定调用拷贝构造函数.
int variable_1 = 3;
// 用 3 直接初始化 variable_2.
int variable_2(3);
// 定义函数内的普通局部 int 变量 variable_3, 对它进行默认初始化.
// 此时没有可读取的确定值; 先写入再读取.
int variable_3;
variable_3 = 3;
// 用值初始化得到的 int 值初始化 variable_4, 初始值为 0. C++03 起.
int variable_4 = int();

// 直接列表初始化与复制列表初始化. C++11 起.
int variable_5{3};
int variable_6 = {3};
// 空列表使这个 int 对象初始化为 0.
int variable_7{};
// 给已有变量 variable_1 赋值为 5; 这里是赋值, 不是初始化.
variable_1 = 5;
```

## 聚合初始化: Type object_1 = {1, 2};

```cpp
// 用 struct 定义 Type 类型, 含有数据成员 member_1 和 member_2.
// 这里的 Type 是聚合类型; 并非所有 struct 都是聚合.
struct Type { int member_1; int member_2; };

// 常用说法: 聚合初始化 Type 对象 object_1.
// 展开说法: 按成员声明顺序, 将 object_1.member_1 和 object_1.member_2 分别初始化为 1 和 2.
// 完整说法: 定义 Type 类型的对象 object_1, 用 {1, 2} 进行聚合初始化.
// 该写法在 C++98 就能使用; C++11 起也称复制列表初始化形式.
Type object_1 = {1, 2};

// 直接列表初始化 Type 对象 object_2, 对此聚合执行聚合初始化. C++11 起.
Type object_2{1, 2};
// 对这个 Type 使用空列表, 两个 int 成员都初始化为 0. C++11 起.
Type object_3{};
```

## 圆括号与花括号的不同含义

```cpp
// 声明函数 function: 无形参, 返回 int. 不是定义 int 对象.
int function();

// 定义 vector 对象 container_1, 包含 3 个值为 2 的元素.
std::vector<int> container_1(3, 2);
// 使用初始化列表构造 vector, 包含两个元素 3 和 2. C++11 起.
// 花括号不一定表示聚合初始化, 也可能调用 initializer_list 构造函数.
std::vector<int> container_2{3, 2};
```
