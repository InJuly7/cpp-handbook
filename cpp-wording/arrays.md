# 数组与字符序列

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## 数组元素, 下标, 二维数组

```cpp
// 定义含 3 个 int 元素的数组 array_1, 用 {1} 对它进行聚合初始化.
int array_1[3] = {1};
// 通过下标表达式 array_1[1] 访问数组元素, 将 2 赋给它.
array_1[1] = 2;
// 定义二维数组, 可说"2 行 3 列", 也可说"含 2 个 int[3] 元素的数组".
int array_2[2][3] = {{1, 2, 3}, {4, 5, 6}};
// pointer 是指向含 3 个 int 元素的数组的指针, 也称数组指针.
int (*pointer)[3] = array_2;
// array_3 是含两个 int 指针的数组, 也称指针数组.
int* array_3[2] = {&array_1[0], &array_1[1]};
// 将 sizeof(array_1) 除以 sizeof(array_1[0]), 用结果初始化 std::size_t 变量 variable.
std::size_t variable = sizeof(array_1) / sizeof(array_1[0]);
```

## 字符数组与 C 字符串

```cpp
// 定义字符数组 array_1, 用字符串字面量 "cat" 初始化它.
char array_1[] = "cat";
// 分别用 strlen 调用表达式和 sizeof 表达式初始化两个 std::size_t 变量.
std::size_t variable_1 = std::strlen(array_1);
std::size_t variable_2 = sizeof(array_1);
// 调用 strcmp 比较字符序列, 将返回值与 0 比较, 用结果初始化 bool 变量 variable_3.
bool variable_3 = std::strcmp(array_1, "cat") == 0;
// 定义含 16 个 char 元素的数组 array_2, 用字符串字面量 "a" 初始化它.
char array_2[16] = "a";
// 调用 strcpy, 将 "cat" 复制到 array_2.
std::strcpy(array_2, "cat");
// 调用 strcat, 将 "s" 拼接到 array_2 中的字符串尾部.
std::strcat(array_2, "s");
```
