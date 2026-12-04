# 常量, 限定符与作用域

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## const 与 volatile

```cpp
// variable_1 是 const int 对象, 常称整型常量; 初始化后不能修改.
const int variable_1 = 3;
// variable_2 是 volatile 限定的 int 对象; 通过 volatile 左值访问它.
// volatile 不提供线程同步, 不能代替原子操作或锁.
volatile int variable_2 = 0;
variable_2 = 1;
// 读取 variable_2 的值, 保存为独立的普通 int 值.
int variable_3 = variable_2;
```

## 块作用域与名字遮蔽

```cpp
// 定义外层块中的局部变量 variable.
int variable = 1;
{
    // 内层同名变量遮蔽外层 variable; 这里使用名字 variable 会找到内层变量.
    int variable = 2;
    variable = 3;
}
// 已离开内层作用域, 此处访问外层 variable.
variable = 4;
```

## static 与 thread_local

```cpp
// 定义函数 function, 每次调用产生下一个编号.
int function() {
    // 局部静态变量: 名字有块作用域, 对象有静态存储期.
    // 状态跨函数调用保留; 不是每次调用都重新初始化.
    static int variable_1 = 0;
    return ++variable_1;
}
// 线程局部变量, 每个线程各自拥有一份对象. C++11 起.
thread_local int variable_2 = 0;
```
