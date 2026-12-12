/* demo-meta
{
  "id": "advanced.metaprogramming.deduced_type_checks",
  "learned": true,
  "title": "用静态断言核对推导类型",
  "standard": "c++11",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "deduced_type_checks"
  ],
  "knowledge_points": [
    "decltype 保留形参声明类型",
    "is_same 在编译期核对 cv 和引用",
    "声明未定义模板可用于诊断观察"
  ],
  "prerequisites": [
    "advanced.type_system.decltype",
    "basic.10_templates.function_template",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/decltype.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

template <class T>
struct Display;
template <class T>
// const T& 等价于 T const&, 表示对 const T 的左值引用.
// 引用绑定后不能换绑. 这里的 const 限定被引用的 T.
// const 左值引用可以绑定左值和右值, 非 const 左值引用只能绑定左值.
void inspect(const T& param) {
    static_assert(std::is_same<T, const int*>::value, "deduced T");
    // T 为 const int*, 因此 param 引用一个指向 const int 的 const 指针.
    // * 前的底层 const 限定指向的 int, * 后的顶层 const 限定指针自身.
    // 用 std::is_same 比较 param 的声明类型和 const int* const&.
    static_assert(std::is_same<decltype(param), const int* const&>::value, "parameter type");
    assert(*param == 7);
    /*
     * 错误用法, 不执行:
     * Display 只有声明而没有定义, 不能创建对象; 诊断会显示实例化后的类型.
     * GCC 14 诊断示例:
     * 'Display<const int* const&> show' has incomplete type
     * Display<decltype(param)> show;
     */
}
int main() {
    const int value = 7;
    // &value 是 const int* 类型的纯右值, 实参类型只有底层 const.
    // T 推导为 const int*, 这里用 const 左值引用绑定临时指针.
    inspect(&value);
}
