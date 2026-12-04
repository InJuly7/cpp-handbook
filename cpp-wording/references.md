# 引用与绑定

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## 左值引用, 别名与赋值

```cpp
// 定义两个 int 对象, 引用的绑定关系与对象的值分别描述.
int variable_1 = 3;
int variable_2 = 5;
// reference 是 int 类型的左值引用, 绑定到对象 variable_1.
// 也可以说: reference 是 variable_1 的别名. 引用本身不是对象.
int& reference = variable_1;
// 将 variable_2 的值赋给 reference 所绑定的 variable_1; 不会改为绑定 variable_2.
// 引用初始化后不能重新绑定到另一个对象.
reference = variable_2;
```

## const 引用与临时对象

```cpp
// 定义可变的 int 对象 variable, 随后通过只读引用观察它.
int variable = 3;
// reference_1 是 const int 类型的左值引用, 常简称 const 引用或只读引用.
// 不能通过 reference_1 修改 variable, 但 variable 仍可通过其他途径修改.
const int& reference_1 = variable;
variable = 5;

// 生成临时 std::string 对象, reference_2 直接绑定到它.
// 这种局部引用初始化使临时对象的生命周期延长到 reference_2 的生命周期结束.
const std::string& reference_2 = std::string("cat");
```

## 右值引用与值类别

```cpp
// 定义 int 对象 variable_1; 后面区分引用类型与表达式值类别.
int variable_1 = 3;
// reference_1 是 int 类型的右值引用, 绑定到临时对象. C++11 起.
int&& reference_1 = 7;
// 表达式 reference_1 是左值, 即使变量的声明类型是 int&&.
int& reference_2 = reference_1;
// std::move(variable_1) 是将亡值表达式; std::move 本身不移动资源.
int&& reference_3 = std::move(variable_1);
// 3 是纯右值表达式; variable_1 是左值表达式.
// 值类别描述表达式, 类型描述对象或表达式的类型; 不混称"右值类型".
int variable_2 = variable_1 + 3;
```
