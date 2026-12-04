# 数组与字符序列

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## 数组元素, 下标, 二维数组

```cpp
// 定义含 3 个 int 元素的数组; 未显式给出的元素初始化为 0.
int array_1[3] = {1};
// 通过下标访问第 2 个元素; 下标从 0 开始.
array_1[1] = 2;
// 定义二维数组, 可说"2 行 3 列", 也可说"含 2 个 int[3] 元素的数组".
int array_2[2][3] = {{1, 2, 3}, {4, 5, 6}};
// pointer 是指向含 3 个 int 元素的数组的指针, 也称数组指针.
int (*pointer)[3] = array_2;
// array_3 是含两个 int 指针的数组, 也称指针数组.
int* array_3[2] = {&array_1[0], &array_1[1]};
// sizeof 查询数组所占字节数; 此处求出元素个数.
std::size_t variable = sizeof(array_1) / sizeof(array_1[0]);
```

## 字符数组与 C 字符串

```cpp
// 用字符串字面量初始化可修改的字符数组, 包含末尾的零字符 '\0'.
char array_1[] = "cat";
// 字符串长度不包含终止符; 数组大小包含终止符.
std::size_t variable_1 = std::strlen(array_1);
std::size_t variable_2 = sizeof(array_1);
// strcmp 比较字符序列内容; 不用指针相等来比较字符串内容.
bool variable_3 = std::strcmp(array_1, "cat") == 0;
// 缓冲区容量足够时复制和拼接 C 字符串.
char array_2[16] = "a";
std::strcpy(array_2, "cat");
std::strcat(array_2, "s");
```
