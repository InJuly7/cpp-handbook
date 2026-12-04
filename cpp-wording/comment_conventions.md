# 代码读法与注释句式

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## 声明, 定义, 初始化与赋值

```cpp
// 声明 int 类型的变量 variable_1.
extern int variable_1;
// 定义 int 类型的变量 variable_2, 对它进行默认初始化.
int variable_2;
// 定义 int 类型的变量 variable_3, 用 3 对它进行复制初始化.
int variable_3 = 3;
// 将 5 赋给 variable_3.
variable_3 = 5;
```

## 类型, 绑定与指向

```cpp
// 定义 int 类型的变量 variable, 用 3 初始化它.
int variable = 3;
// 定义 int 左值引用 reference_1, 绑定到 variable.
int& reference_1 = variable;
// 定义 const int 左值引用 reference_2, 绑定到 variable.
const int& reference_2 = variable;
// 定义指向 int 的指针 pointer, 用 variable 的地址初始化它.
int* pointer = &variable;
// 解引用 pointer, 将 7 赋给所指对象.
*pointer = 7;
```

## 函数定义与调用

```cpp
// 定义函数 function, 形参 parameter 是 int 左值引用, 返回类型为 void.
void function(int& parameter) {
    // 将 7 赋给 parameter 所绑定的对象.
    parameter = 7;
}
int main() {
    int variable = 3;
    // 调用 function, 传入实参 variable; 形参 parameter 绑定到 variable.
    function(variable);
}
```
