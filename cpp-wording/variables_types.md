# 变量命名与基本类型

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## 变量名, 类型, 对象, 值

```cpp
// variable_1 是变量名, 也称标识符; 它的类型是 int.
// 定义 int 类型的变量 variable_1, 初始值为 3, 3 是整数字面量.
// 也可以说: variable_1 是一个 int 对象.
int variable_1 = 3;

// variable_1 + 1 是加法表达式.
// 计算 variable_1 + 1 的值, 用计算结果初始化 variable_2.
int variable_2 = variable_1 + 1;
```

## 整数, 浮点, 字符, 布尔类型

```cpp
// int: 整型, 整数类型, int 类型, 有符号整数类型.
int variable_1 = 3;
// short: 短整型, short 类型; short 与 short int 是同一类型.
short variable_2 = 2;
// long: 长整型, long 类型; 不保证比 int 占用更多字节.
long variable_3 = 100L;
// long long: 长长整型, long long 类型. C++11 起.
long long variable_4 = 1000LL;
// unsigned int: 无符号整型, unsigned int 类型.
unsigned int variable_5 = 3u;
// signed char: 有符号字符类型; unsigned char: 无符号字符类型.
// char, signed char, unsigned char 是三个不同类型.
signed char variable_6 = 3;
unsigned char variable_7 = 3u;

// float: 浮点类型, 单精度浮点类型, float 类型.
float variable_8 = 0.5f;
// double: 浮点类型, 双精度浮点类型, double 类型.
double variable_9 = 0.5;
// long double: 扩展精度浮点类型, long double 类型.
// 不保证比 double 精度更高; 这些名称也不保证固定字节数.
long double variable_10 = 0.5L;

// char: 字符类型, char 类型.
char variable_11 = 'A';
// bool: 布尔类型, bool 类型; true 和 false 是布尔字面量.
bool variable_12 = true;
```

## 字面量, 后缀, 转义字符

```cpp
// 十进制, 十六进制, 八进制整数字面量, 都表示整数 16.
int variable_1 = 16;
int variable_2 = 0x10;
int variable_3 = 020;
// 二进制字面量与数字分隔符. C++14 起.
int variable_4 = 0b10000;
int variable_5 = 10'000;
// f 指定 float 类型, L 指定 long double 类型.
float variable_6 = 1.0f;
long double variable_7 = 1.0L;
// \n 是换行转义字符; \0 是零字符, 也称空字符.
char variable_8 = '\n';
char variable_9 = '\0';
```
