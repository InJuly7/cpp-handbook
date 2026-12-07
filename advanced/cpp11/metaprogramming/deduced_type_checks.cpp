/* demo-meta
{
  "id": "advanced.metaprogramming.deduced_type_checks",
  "learned": false,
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
    "advanced.metaprogramming.type_traits",
    "advanced.type_system.decltype",
    "basic.10_templates.function_template"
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
void inspect(const T& param) {
    static_assert(std::is_same<T, const int*>::value, "deduced T");
    // T 是推导出的指针类型, decltype(param) 则额外保留形参声明中的 const 和 &.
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
    inspect(&value);
}
