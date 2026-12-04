# 函数, 形参与实参

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## 函数名, 形参列表, 返回类型, 函数体

```cpp
// function_1 是函数名; parameter_1, parameter_2 是形参, 也称形式参数.
// 两个形参的类型都是 int; 返回类型也是 int.
int function_1(int parameter_1, int parameter_2) {
    // return 返回计算结果, 并结束本次函数调用.
    return parameter_1 + parameter_2;
}
// void 表示函数不返回值.
void function_2(int& parameter) { parameter = 0; }
```

## 调用, 实参, 按值传参, 返回值

```cpp
// parameter_1 按值接收实参的值; 也称值传递, 值形参.
// 修改 int 形参 parameter_1 不会修改调用方的 int 对象.
int function(int parameter_1, int parameter_2) { parameter_1 += parameter_2; return parameter_1; }
int variable_1 = 3;
// 调用 function, 传入实参 variable_1 和 4; 实参也称实际参数.
// variable_1 是变量表达式, 4 是字面量; 实参不一定是变量.
// 用函数返回值初始化 variable_2, 也可说"保存本次调用的结果".
int variable_2 = function(variable_1, 4);
```

## 引用形参绑定实参对象

```cpp
// 形参 parameter 是 int 类型的左值引用, 调用时绑定到对应的实参对象.
// 也可说"按引用传参"; 通过 parameter 赋值会修改调用方的对象.
void function(int& parameter) { parameter = 7; }
int main() {
    int variable = 3;
    // 本次调用中, 形参 parameter 绑定到调用方的 variable.
    function(variable);
}
```

## const 引用形参与转换得到的临时对象

```cpp
// parameter 是 const std::string 类型的左值引用, 不能通过它修改所绑定的对象.
std::size_t function(const std::string& parameter) { return parameter.size(); }
std::string object = "cat";
// parameter 直接绑定到实参对象 object, 不复制该字符串对象.
std::size_t variable_1 = function(object);
// 字符串字面量先转换为临时 std::string 对象, parameter 绑定到该临时对象.
// 临时对象在本次调用期间有效, 在本行完整表达式结束时销毁.
std::size_t variable_2 = function("hello");
```

## 指针形参与指针引用形参

```cpp
// parameter 按值接收指针值的副本; 修改 parameter 不改变调用方的指针.
// 通过有效的 parameter 解引用赋值, 会修改它所指向的对象.
void function_1(int* parameter) { *parameter = 7; }
// parameter_1 是指针引用形参, 绑定到调用方的指针对象.
// parameter_2 是 int 引用形参, 绑定到目标 int 对象.
// 给 parameter_1 赋值会改变调用方指针的指向.
void function_2(int*& parameter_1, int& parameter_2) { parameter_1 = &parameter_2; }
```

## 默认实参, 重载, 递归, 回调

```cpp
// 默认实参, 口语也称默认参数: 省略尾部实参时使用 2.
int function_1(int parameter_1, int parameter_2 = 2) { return parameter_1 * parameter_2; }
// 函数重载: 同名函数按形参类型或数量区分; 不能只靠返回类型区分.
int function_2(int parameter) { return parameter * 2; }
double function_2(double parameter) { return parameter * 2.0; }
// 递归调用: 函数调用自身; parameter <= 1 是递归终止条件. 此例只接收小的非负数.
int function_3(int parameter) { return parameter <= 1 ? 1 : parameter * function_3(parameter - 1); }
// parameter_1 是函数指针形参, 通过它调用传入的回调函数.
int function_4(int (*parameter_1)(int), int parameter_2) { return parameter_1(parameter_2); }
```
