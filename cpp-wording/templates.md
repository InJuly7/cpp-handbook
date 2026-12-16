# 模板与模板实参

[返回总目录](../CPP_WORDING.md) | [通用名称约定](naming.md)

## 函数模板, 类型形参, 推导, 实例化

```cpp
// 定义函数模板; T 是类型模板形参, 也称模板类型参数.
template <typename T>
T function(T parameter) { return parameter + parameter; }
// 从函数实参 3 推导模板实参 T 为 int, 使用对应模板实例.
int variable_1 = function(3);
// 显式指定模板实参为 double.
double variable_2 = function<double>(3);
```

## 引用形参

```cpp
// 声明函数模板 function_1, parameter 是 T 的左值引用.
template <class T>
void function_1(T& parameter);
// 声明函数模板 function_2, parameter 是 const T 的左值引用.
template <class T>
void function_2(const T& parameter);
// 声明函数模板 function_3, parameter 是 const T 的右值引用.
template <class T>
void function_3(const T&& parameter);
```

## 类模板, 非类型形参, 全特化与偏特化

```cpp
// 主模板: T 是类型模板形参.
template <class T>
struct Type { T member; };
// 全特化: 为确切的 int 模板实参提供实现.
template <>
struct Type<int> { int member; };
// 偏特化: 为指针这一类模板实参提供实现.
template <class T>
struct Type<T*> { T* member; };
// 定义函数模板 function; T 是类型模板形参, N 是 std::size_t 类型的非类型模板形参.
template <class T, std::size_t N>
std::size_t function(const T (&parameter)[N]) { return N; }
// 实例化类模板, 得到 Type<double> 类型的对象.
Type<double> object = {0.5};
```

## 依赖类型, typename, 别名模板

```cpp
// 用 typedef 将 Alias_1 定义为 int 的类型别名.
typedef int Alias_1;
// using 类型别名与别名模板. C++11 起.
using Alias_2 = unsigned int;
template <class T>
using Alias_3 = std::vector<T>;
// T::value_type 依赖模板形参, typename 表明它是类型名.
template <class T>
struct Type { typedef typename T::value_type Alias_4; };
```

## 参数包, 包展开, 折叠表达式

```cpp
// Types 是模板类型参数包, parameter_pack 是函数参数包. C++11 起.
template <class... Types>
std::size_t function_1(Types... parameter_pack) { return sizeof...(parameter_pack); }
// 定义函数模板 function_2, 在返回的初始值列表中展开 static_cast<int>(parameter_pack).
template <class... Types>
std::vector<int> function_2(Types... parameter_pack) { return {static_cast<int>(parameter_pack)...}; }
// 折叠表达式: 将参数包按加法折叠, 0 是初始值. C++17 起.
template <class... Types>
auto function_3(Types... parameter_pack) { return (0 + ... + parameter_pack); }
```

## 变量模板, 类型别名与索引序列

```cpp
// 定义变量模板 variable, 用 std::is_pointer<T>::value 初始化对应的 bool 常量.
template <class T>
constexpr bool variable = std::is_pointer<T>::value;
// 将 std::remove_reference_t<int&> 表示的类型命名为 Alias.
using Alias = std::remove_reference_t<int&>;
// 定义 std::index_sequence<0, 1, 2> 类型的对象 object, 用空列表直接初始化它.
std::make_index_sequence<3> object{};
// 声明函数模板 function, I 是 std::size_t 类型的非类型模板参数包.
// 在形参类型 std::index_sequence<I...> 中展开 I.
template <std::size_t... I>
void function(std::index_sequence<I...>);
```

## 类型萃取, SFINAE, 编译期分支

```cpp
// 用 remove_reference 类型特征移除 int& 的引用, 将所得类型定义为别名 Alias.
using Alias = std::remove_reference<int&>::type;
static_assert(std::is_same<Alias, int>::value, "same type");
// 取 const int& 经过 std::decay 退化后的类型, 将它命名为 Decayed.
using Decayed = std::decay<const int&>::type;
// 用 enable_if 在返回类型中写出 is_integral<T> 约束, 采用 SFINAE 写法.
template <class T>
typename std::enable_if<std::is_integral<T>::value, T>::type function_1(T parameter) {
    return parameter;
}
// 定义函数模板 function_2, 用 if constexpr 写编译期条件分支, 条件为 is_integral_v<T>.
template <class T>
int function_2(T) {
    if constexpr (std::is_integral_v<T>) { return 1; }
    else { return 2; }
}
```
