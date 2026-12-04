# 类型推导, 枚举与类型查询

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## auto, decltype, decltype(auto)

```cpp
// 定义 const int 对象 variable_1, 用于对照不同类型推导规则.
const int variable_1 = 3;
// auto 按初始化表达式推导类型; 此处按值推导得到 int. C++11 起.
auto variable_2 = variable_1;
// auto& 保留引用关系, 此处得到 const int&.
auto& reference_1 = variable_1;
// 未加括号的名字使用声明类型, 此处得到 const int.
decltype(variable_1) variable_3 = 3;
// 带括号的左值表达式得到左值引用类型, 此处是 const int&.
decltype((variable_1)) reference_2 = variable_1;
// decltype(auto) 按 decltype 规则推导, 此处仍为 const int&. C++14 起.
decltype(auto) reference_3 = (variable_1);
// auto 不保证得到独立值: vector<bool> 下标可能返回代理对象.
std::vector<bool> container{true};
auto variable_5 = container[0];
// 显式提取 bool 值, 与后续容器修改独立.
bool variable_4 = static_cast<bool>(container[0]);
```

## 返回类型推导与尾置返回类型

```cpp
// 尾置返回类型: -> 后面给出返回类型, decltype 可使用形参名. C++11 起.
template <class T>
auto function_1(T parameter_1, T parameter_2) -> decltype(parameter_1 + parameter_2) { return parameter_1 + parameter_2; }
// auto 返回类型由 return 表达式推导; 此处按值返回 int. C++14 起.
auto function_2() { return 3; }
// decltype(auto) 返回类型保留左值表达式的引用性质. C++14 起.
decltype(auto) function_3(int& parameter) { return (parameter); }
```

## 枚举, 底层类型, 结构化绑定, 类模板实参推导

```cpp
// 无作用域枚举, 也称非限域枚举; enumerator_1 进入所在作用域.
enum Type_1 { enumerator_1, enumerator_2, enumerator_3 };
// 有作用域枚举, 也称限域枚举或枚举类; unsigned int 是底层类型. C++11 起.
enum class Type_2 : unsigned int { enumerator_4, enumerator_5 };
// 用限定名访问枚举项, 显式转换为整数.
unsigned int variable_1 = static_cast<unsigned int>(Type_2::enumerator_5);
// 类模板实参推导, 从构造实参推导 pair 的模板实参. C++17 起.
std::pair object(1, 2);
// 结构化绑定, 此处以引用方式给两个成员引入名字. C++17 起.
auto& [variable_2, variable_3] = object;
```
