# 运算符与类型转换

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## 算术, 比较, 逻辑, 条件运算

```cpp
// 定义 int 变量 variable_1 和 variable_2, 分别用 7 和 2 初始化.
int variable_1 = 7, variable_2 = 2;
// 用 variable_1 除以 variable_2 的结果初始化 int 变量 variable_3.
int variable_3 = variable_1 / variable_2;
// 求余, 也称取余; % 是余数运算符.
int variable_4 = variable_1 % variable_2;
// 比较 variable_1 是否大于 variable_2, 得到 bool 值.
bool variable_5 = variable_1 > variable_2;
// 将两个比较表达式作逻辑与运算, 用结果初始化 bool 变量 variable_6.
bool variable_6 = variable_2 != 0 && variable_1 / variable_2 > 1;
// 将两个比较表达式作逻辑或运算, 用结果初始化 bool 变量 variable_7.
bool variable_7 = variable_1 == 7 || variable_2 == 0;
// 逻辑非: 对布尔条件取反.
bool variable_8 = !variable_7;
// 用条件表达式初始化 int 变量 variable_9; ?: 称条件运算符, 也称三目运算符.
int variable_9 = variable_1 > variable_2 ? variable_1 : variable_2;
```

## 赋值, 自增与位运算

```cpp
// 定义计数变量 variable_1, 初始值为 1.
int variable_1 = 1;
// 复合赋值: 将 variable_1 增加 2.
variable_1 += 2;
// 对 variable_1 使用后置自增, 用该表达式初始化 variable_2.
int variable_2 = variable_1++;
// 对 variable_1 使用前置自增, 用该表达式初始化 variable_3.
int variable_3 = ++variable_1;

unsigned int variable_4 = 0u;
// 将 1u 左移 2 位, 与 variable_4 作按位或复合赋值.
variable_4 |= 1u << 2;
// 将 variable_4 与左移表达式作按位与运算, 再与 0u 比较是否不等.
bool variable_5 = (variable_4 & (1u << 2)) != 0u;
// 对左移表达式分别使用按位异或复合赋值, 按位取反和按位与复合赋值.
variable_4 ^= 1u << 1;
variable_4 &= ~(1u << 2);
// 将 variable_4 右移 1 位, 再与 7u 作按位与运算, 用结果初始化 variable_6.
unsigned int variable_6 = (variable_4 >> 1) & 7u;
```

## 隐式转换, 显式转换与条件判断

```cpp
// 将整数 3 隐式转换为 double, 用转换结果初始化 variable_1.
double variable_1 = 3;
// 用 static_cast 将加法表达式显式转换为 int, 初始化 variable_2.
int variable_2 = static_cast<int>(variable_1 + 0.5);
// 将 int 变量 variable_2 的值隐式转换为 bool, 初始化 variable_3.
bool variable_3 = variable_2;
// 将 bool 变量 variable_3 的值隐式转换为 int, 初始化 variable_4.
int variable_4 = variable_3;
// 定义 long 变量 variable_5; 用 if 判断其值是否位于 int 的可表示范围内.
long variable_5 = 7;
if (variable_5 >= std::numeric_limits<int>::min() && variable_5 <= std::numeric_limits<int>::max()) {
    variable_2 = static_cast<int>(variable_5);
}
```
