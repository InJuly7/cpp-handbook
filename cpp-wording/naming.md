# 通用名称约定

[返回总目录](../CPP_WORDING.md)

## 单个名称不编号, 多个同类名称从 1 开始编号

```cpp
// function 是函数名; parameter 是形参名.
// 只有一个形参时, 直接使用 parameter.
int function(int parameter) { return parameter; }
```

```cpp
// function 是函数名; parameter_1, parameter_2 是两个形参名.
// 同一个函数有多个形参时, 按声明顺序编号.
int function(int parameter_1, int parameter_2) {
    return parameter_1 + parameter_2;
}
```

```cpp
// 多个不同函数需要同时出现时, 用 function_1, function_2 区分.
// 形参按各自函数单独编号: 两个函数都只有一个形参, 都使用 parameter.
int function_1(int parameter) { return parameter; }
int function_2(int parameter) { return parameter * 2; }
```

## 变量, 对象, 引用, 指针与数组

```cpp
// 普通变量用 variable; 多个变量用 variable_1, variable_2.
int variable_1 = 3;
int variable_2 = 5;
// 引用用 reference, 注释写清绑定关系.
int& reference = variable_1;
// 指针用 pointer, 注释写清指向关系.
int* pointer = &variable_2;
// 数组用 array; 需要多个数组时用 array_1, array_2.
int array[3] = {1, 2, 3};
```

```cpp
// 自定义类型用 Type, 数据成员用 member, 成员函数仍用 function.
struct Type {
    int member;
    int function() const { return member; }
};
// 类类型对象用 object; 普通变量也是对象, 此处按叙述重点选择名称.
Type object = {3};
// 容器用 container, 迭代器用 iterator.
std::vector<int> container{1, 2, 3};
auto iterator = container.begin();
```

## 类型, 模板与其他名称

```cpp
// 类型别名用 Alias; 模板类型形参沿用 T, 非类型形参沿用 N.
using Alias = int;
template <class T, std::size_t N>
struct Type { T array[N]; };
// 类型参数包用 Types, 函数参数包用 parameter_pack.
template <class... Types>
std::size_t function(Types... parameter_pack) { return sizeof...(parameter_pack); }
```

```cpp
// 命名空间用 scope, 宏用 MACRO, 枚举项用 enumerator.
namespace scope { enum Type { enumerator }; }
#define MACRO 3
#undef MACRO
// Lambda 初始化捕获中新引入的名称用 capture.
auto object = [capture = 3] { return capture; };
```

## 代码与注释保持一致

```cpp
// 形参 parameter 是 int 类型的左值引用, 调用时绑定到实参对象.
// 通过 parameter 赋值会修改调用方的对象.
void function(int& parameter) { parameter = 7; }

int main() {
    int variable = 3;
    // 本次调用中, 形参 parameter 绑定到调用方的 variable.
    function(variable);
}
```

每个代码段独立命名. 同一代码段中, 同一实体的声明, 使用和注释使用同一个名字; 重载函数保持同名, 遮蔽示例保留同名关系.

通用名称使用合法 C++ 标识符, 不加尖括号或 `_name` 后缀. 关键词, `main`, 运算符名称和标准库名称保留原样; 数值与字面量按知识点保留具体示例. 形参根据所在函数命名, 不因其类型是指针或引用而改叫 pointer 或 reference.
