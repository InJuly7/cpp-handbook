# 条件分支与循环

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## if, else if, else, switch

```cpp
// 定义 int 变量 variable_1, 用 75 初始化它.
int variable_1 = 75;
int variable_2 = 0;
// if 判断 variable_1 是否大于等于 90; else if 判断是否大于等于 60.
if (variable_1 >= 90) {
    variable_2 = 3;
} else if (variable_1 >= 60) {
    variable_2 = 2;
} else {
    // else 子句: 将 1 赋给 variable_2.
    variable_2 = 1;
}
// 用 variable_2 作为 switch 条件, 写出 case 3, case 2 和 default 标签.
switch (variable_2) {
    case 3: variable_1 = 100; break;
    case 2: variable_1 = 60; break;
    // default 标签后的语句: 将 0 赋给 variable_1, 再执行 break.
    default: variable_1 = 0; break;
}
```

## for, while, do while, break, continue

```cpp
// 定义 int 变量 variable_1, 用 0 初始化它.
int variable_1 = 0;
// for 语句: 初始化 variable_2 为 0, 条件是 variable_2 < 5, 迭代表达式是 ++variable_2.
for (int variable_2 = 0; variable_2 < 5; ++variable_2) {
    // 当 variable_2 等于 1 时, 执行 continue 语句, 继续下一轮循环.
    if (variable_2 == 1) { continue; }
    // 当 variable_2 等于 4 时, 执行 break 语句, 跳出循环.
    if (variable_2 == 4) { break; }
    // 累加当前 variable_2 的值.
    variable_1 += variable_2;
}
// while 循环的条件是 variable_1 < 10, 循环体对 variable_1 作前置自增.
while (variable_1 < 10) { ++variable_1; }
// do-while 循环体对 variable_1 作前置自减, 条件是 variable_1 > 5.
do { --variable_1; } while (variable_1 > 5);
```

## 范围 for: 值声明, 引用声明, const 引用声明

```cpp
// 定义 vector<int> 对象 container, 用 {1, 2, 3} 直接列表初始化它.
std::vector<int> container{1, 2, 3};
// 范围 for 语句, 用 auto 声明值变量 variable_1 遍历 container.
for (auto variable_1 : container) { variable_1 += 1; }
// 范围 for 语句, 用 auto& 声明左值引用 variable_1, 绑定到当前元素.
for (auto& variable_1 : container) { variable_1 += 1; }
// 定义 int 变量 variable_2, 用 0 初始化它.
int variable_2 = 0;
// 范围 for 语句, 用 const auto& 声明左值引用 variable_1, 绑定到当前元素.
for (const auto& variable_1 : container) { variable_2 += variable_1; }
```
