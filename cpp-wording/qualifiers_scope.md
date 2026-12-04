# 常量, 限定符与作用域

[返回总目录](../CPP_WORDING.md) | [通用名称约定](naming.md)

## const 与 volatile

```cpp
// 定义 const int 对象 variable_1, 用 3 初始化它.
const int variable_1 = 3;
// 定义 volatile int 对象 variable_2, 用 0 初始化它.
volatile int variable_2 = 0;
variable_2 = 1;
// 用 volatile int 对象 variable_2 的值初始化 int 变量 variable_3.
int variable_3 = variable_2;
```

## 块作用域与名字遮蔽

```cpp
// 定义外层块中的局部变量 variable.
int variable = 1;
{
    // 在内层块中定义同名 int 变量 variable, 遮蔽外层名字 variable.
    int variable = 2;
    variable = 3;
}
// 将 4 赋给外层变量 variable.
variable = 4;
```

## static 与 thread_local

```cpp
// 定义无形参且返回 int 的函数 function.
int function() {
    // 定义局部静态 int 变量 variable_1, 用 0 初始化它.
    static int variable_1 = 0;
    return ++variable_1;
}
// 定义 thread_local int 变量 variable_2, 用 0 初始化它.
thread_local int variable_2 = 0;
```
