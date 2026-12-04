# 函数, 形参与实参

[返回总目录](../CPP_WORDING.md) | [通用名称约定](naming.md)

## 函数名, 形参列表, 返回类型, 函数体

```cpp
// function_1 是函数名; parameter_1, parameter_2 是形参, 也称形式参数.
// 两个形参的类型都是 int; 返回类型也是 int.
int function_1(int parameter_1, int parameter_2) {
    // 返回 parameter_1 与 parameter_2 的和.
    return parameter_1 + parameter_2;
}
// 定义函数 function_2, 形参是 int 左值引用, 返回类型为 void.
void function_2(int& parameter) { parameter = 0; }
```

## 调用, 实参, 按值传参, 返回值

```cpp
// parameter_1 按值接收实参的值; 也称值传递, 值形参.
int function(int parameter_1, int parameter_2) { parameter_1 += parameter_2; return parameter_1; }
int variable_1 = 3;
// 调用 function, 传入实参 variable_1 和 4; 实参也称实际参数.
// 本次调用的第一个实参是变量表达式 variable_1, 第二个实参是整数字面量 4.
// 用函数返回值初始化 variable_2, 也可说"保存本次调用的结果".
int variable_2 = function(variable_1, 4);
```

## 引用形参绑定实参对象

```cpp
// 形参 parameter 是 int 类型的左值引用, 调用时绑定到对应的实参对象.
// 也可读作: function 按引用接收 int 实参, 函数体将 7 赋给所绑定的对象.
void function(int& parameter) { parameter = 7; }
int main() {
    int variable = 3;
    // 本次调用中, 形参 parameter 绑定到调用方的 variable.
    function(variable);
}
```

## 引用返回类型与调用结果

```cpp
// 定义函数 function, 形参 parameter 为 int 左值引用, 返回类型为 int 左值引用.
int& function(int& parameter) { return parameter; }
int variable_1 = 3;
// 用 function(variable_1) 返回的引用初始化 reference, reference 绑定到 variable_1.
int& reference = function(variable_1);
// 用 function(variable_1) 所指代对象的值初始化 int 变量 variable_2.
int variable_2 = function(variable_1);
// 将 7 赋给调用表达式 function(variable_1) 所指代的 variable_1.
function(variable_1) = 7;
```

## const 引用形参与转换得到的临时对象

```cpp
// 定义函数 function, 形参 parameter 是 const std::string 左值引用, 返回 std::size_t.
std::size_t function(const std::string& parameter) { return parameter.size(); }
std::string object = "cat";
// 调用 function, 形参 parameter 绑定到实参对象 object, 用返回值初始化 variable_1.
std::size_t variable_1 = function(object);
// 字符串字面量先转换为临时 std::string 对象, parameter 绑定到该临时对象.
std::size_t variable_2 = function("hello");
```

## 指针形参与指针引用形参

```cpp
// 定义函数 function_1, 形参 parameter 是指向 int 的指针.
// 函数体解引用 parameter, 将 7 赋给所指向的对象.
void function_1(int* parameter) { *parameter = 7; }
// parameter_1 是指针引用形参, 绑定到调用方的指针对象.
// parameter_2 是 int 引用形参, 绑定到目标 int 对象.
// 函数体将 parameter_2 所绑定对象的地址赋给 parameter_1 所绑定的指针.
void function_2(int*& parameter_1, int& parameter_2) { parameter_1 = &parameter_2; }
```

## 默认实参, 重载, 递归, 回调

```cpp
// 定义函数 function_1, 为形参 parameter_2 指定默认实参 2.
int function_1(int parameter_1, int parameter_2 = 2) { return parameter_1 * parameter_2; }
// 定义 function_2 的两个重载, 形参类型分别为 int 和 double.
int function_2(int parameter) { return parameter * 2; }
double function_2(double parameter) { return parameter * 2.0; }
// 定义递归函数 function_3; return 中用条件表达式选择 1 或乘积表达式.
int function_3(int parameter) { return parameter <= 1 ? 1 : parameter * function_3(parameter - 1); }
// parameter_1 是函数指针形参, 通过它调用传入的回调函数.
int function_4(int (*parameter_1)(int), int parameter_2) { return parameter_1(parameter_2); }
```
