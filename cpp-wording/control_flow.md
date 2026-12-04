# 条件分支与循环

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## if, else if, else, switch

```cpp
// 定义分数 variable_1, 根据它的值选择分支.
int variable_1 = 75;
int variable_2 = 0;
// 条件为 true 时执行对应分支; else if 继续判断其他条件.
if (variable_1 >= 90) {
    variable_2 = 3;
} else if (variable_1 >= 60) {
    variable_2 = 2;
} else {
    // 前面的条件都不满足时执行 else 分支.
    variable_2 = 1;
}
// 根据 variable_2 的值选择 case; break 退出 switch.
switch (variable_2) {
    case 3: variable_1 = 100; break;
    case 2: variable_1 = 60; break;
    // 没有匹配的 case 时执行 default 分支.
    default: variable_1 = 0; break;
}
```

## for, while, do while, break, continue

```cpp
// 定义累加变量 variable_1, 用于保存循环中的累计结果.
int variable_1 = 0;
// variable_2 是循环变量: 先初始化, 每轮判断条件, 循环体执行后再递增.
for (int variable_2 = 0; variable_2 < 5; ++variable_2) {
    // 跳过本轮剩余循环体, 接着执行 for 的递增表达式.
    if (variable_2 == 1) { continue; }
    // 退出最近一层循环.
    if (variable_2 == 4) { break; }
    // 累加当前 variable_2 的值.
    variable_1 += variable_2;
}
// while 先判断条件, 条件为 true 时执行循环体.
while (variable_1 < 10) { ++variable_1; }
// do while 先执行循环体再判断条件, 至少执行一次.
do { --variable_1; } while (variable_1 > 5);
```

## 范围 for: 按值, 按引用, 只读遍历

```cpp
// 列表初始化 vector 对象 container, 保存三个 int 元素.
std::vector<int> container{1, 2, 3};
// 按值遍历: variable_1 是当前 int 元素的副本. C++11 起.
for (auto variable_1 : container) { variable_1 += 1; }
// 按引用遍历: variable_1 绑定到当前元素, 修改它会修改容器元素.
for (auto& variable_1 : container) { variable_1 += 1; }
// 按 const 引用遍历: 直接读取元素, 不通过 variable_1 修改它.
int variable_2 = 0;
for (const auto& variable_1 : container) { variable_2 += variable_1; }
```
