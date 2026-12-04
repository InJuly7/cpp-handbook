# 模板与模板实参

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## 函数模板, 类型形参, 推导, 实例化

```cpp
// 定义函数模板; T 是类型模板形参, 也称模板类型参数.
// 这里 template<class T> 与 template<typename T> 都可用.
template <typename T>
T function(T parameter) { return parameter + parameter; }
// 从函数实参 3 推导模板实参 T 为 int, 使用对应模板实例.
int variable_1 = function(3);
// 显式指定模板实参为 double.
double variable_2 = function<double>(3);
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
// N 是非类型模板形参; 从数组引用实参推导数组长度.
template <class T, std::size_t N>
std::size_t function(const T (&parameter)[N]) { return N; }
// 实例化类模板, 得到 Type<double> 类型的对象.
Type<double> object = {0.5};
```

## 依赖类型, typename, 别名模板

```cpp
// 用 typedef 定义类型别名; Alias_1 与 int 是同一类型, 不是新类型.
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
// 包展开: 为每个 parameter_pack 分别生成一个初始化项.
template <class... Types>
std::vector<int> function_2(Types... parameter_pack) { return {static_cast<int>(parameter_pack)...}; }
// 折叠表达式: 将参数包按加法折叠, 0 是初始值. C++17 起.
template <class... Types>
auto function_3(Types... parameter_pack) { return (0 + ... + parameter_pack); }
```

## 类型萃取, SFINAE, 编译期分支

```cpp
// 类型萃取, 也称类型特征: 查询类型性质或生成变换后的类型. C++11 起.
using Alias = std::remove_reference<int&>::type;
static_assert(std::is_same<Alias, int>::value, "same type");
// enable_if 在替换后的条件不满足时使该候选替换失败, 称 SFINAE.
// 这里只接收整数类型; 不笼统地说"模板里写错也不报错".
template <class T>
typename std::enable_if<std::is_integral<T>::value, T>::type function_1(T parameter) {
    return parameter;
}
// if constexpr 是编译期条件分支; _v 是类型特征的值形式. C++17 起.
template <class T>
int function_2(T) {
    if constexpr (std::is_integral_v<T>) { return 1; }
    else { return 2; }
}
```
