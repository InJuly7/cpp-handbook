# 运算符与类型转换

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## 算术, 比较, 逻辑, 条件运算

```cpp
// 定义两个 int 对象 variable_1 和 variable_2, 用于下面的运算.
int variable_1 = 7, variable_2 = 2;
// 计算 variable_1 与 variable_2 的商; 整数除法的结果为整数.
int variable_3 = variable_1 / variable_2;
// 求余, 也称取余; % 是余数运算符.
int variable_4 = variable_1 % variable_2;
// 比较 variable_1 是否大于 variable_2, 得到 bool 值.
bool variable_5 = variable_1 > variable_2;
// 逻辑与短路求值: 仅当 variable_2 != 0 为 true 时才求值右操作数.
bool variable_6 = variable_2 != 0 && variable_1 / variable_2 > 1;
// 逻辑或短路求值: 仅当左操作数为 false 时才求值右操作数.
bool variable_7 = variable_1 == 7 || variable_2 == 0;
// 逻辑非: 对布尔条件取反.
bool variable_8 = !variable_7;
// 条件运算符, 也称三目运算符; 根据条件选择结果表达式.
int variable_9 = variable_1 > variable_2 ? variable_1 : variable_2;
```

## 赋值, 自增与位运算

```cpp
// 定义计数变量 variable_1, 初始值为 1.
int variable_1 = 1;
// 复合赋值: 将 variable_1 增加 2.
variable_1 += 2;
// 后置自增: variable_2 接收递增前的值, variable_1 增加 1.
int variable_2 = variable_1++;
// 前置自增: 先将 variable_1 增加 1, variable_3 接收递增后的值.
int variable_3 = ++variable_1;

unsigned int variable_4 = 0u;
// 左移得到位掩码; 按位或用于设置标志位.
variable_4 |= 1u << 2;
// 按位与检查对应位是否置位.
bool variable_5 = (variable_4 & (1u << 2)) != 0u;
// 按位异或翻转标志位; 按位取反配合按位与清除标志位.
variable_4 ^= 1u << 1;
variable_4 &= ~(1u << 2);
// 右移后用掩码提取最低 3 位, 得到指定字段.
unsigned int variable_6 = (variable_4 >> 1) & 7u;
```

## 隐式转换, 显式转换与范围检查

```cpp
// 将整数 3 隐式转换为 double, 用转换结果初始化 variable_1.
double variable_1 = 3;
// 使用 static_cast 显式转换; 此处在 int 可表示范围内截去小数部分.
int variable_2 = static_cast<int>(variable_1 + 0.5);
// 非零数值转换为 true, 零转换为 false.
bool variable_3 = variable_2;
// true 转换为整数 1, false 转换为整数 0.
int variable_4 = variable_3;
// 转换前检查目标类型可表示的范围, 避免把转换当作范围检查.
long variable_5 = 7;
if (variable_5 >= std::numeric_limits<int>::min() && variable_5 <= std::numeric_limits<int>::max()) {
    variable_2 = static_cast<int>(variable_5);
}
```
