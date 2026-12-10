# 引用与绑定

[返回总目录](../CPP_WORDING.md) | [通用名称约定](naming.md)

## 左值引用, 别名与赋值

```cpp
// 定义 int 变量 variable_1 和 variable_2, 分别用 3 和 5 初始化.
int variable_1 = 3;
int variable_2 = 5;
// reference 是 int 类型的左值引用, 绑定到对象 variable_1.
// 也可以读作: 定义 variable_1 的左值引用 reference.
int& reference = variable_1;
// 将 variable_2 的值赋给 reference 所绑定的 variable_1.
reference = variable_2;
```

## const 引用与临时对象

```cpp
// 定义 int 变量 variable, 用 3 初始化它.
int variable = 3;
// reference_1 是 const int 类型的左值引用, 常简称 const 引用或只读引用.
const int& reference_1 = variable;
variable = 5;

// 生成临时 std::string 对象, reference_2 直接绑定到它.
const std::string& reference_2 = std::string("cat");
```

## 右值引用与值类别

```cpp
// 定义 int 变量 variable_1, 用 3 初始化它.
int variable_1 = 3;
// reference_1 是 int 类型的右值引用, 绑定到临时对象. C++11 起.
int&& reference_1 = 7;
// 定义 int 左值引用 reference_2, 绑定到由左值表达式 reference_1 指代的对象.
int& reference_2 = reference_1;
// 定义 int 右值引用 reference_3, 用将亡值表达式 std::move(variable_1) 初始化它.
int&& reference_3 = std::move(variable_1);
// variable_1 是左值表达式, 3 和 variable_1 + 3 是纯右值表达式.
// 用加法表达式 variable_1 + 3 初始化 int 变量 variable_2.
int variable_2 = variable_1 + 3;
int function();
// 用按值返回 int 的 function 调用表达式初始化右值引用 reference_4.
int&& reference_4 = function();
```
