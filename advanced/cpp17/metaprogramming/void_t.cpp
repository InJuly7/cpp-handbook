/* demo-meta
{
  "id": "advanced.metaprogramming.void_t",
  "learned": true,
  "title": "void_t 检测嵌套类型",
  "standard": "c++17",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "void_t"
  ],
  "knowledge_points": [
    "void_t 把有效类型映射为 void",
    " 部分特化进行检测",
    " 缺少成员时回退主模板"
  ],
  "prerequisites": [
    "basic.10_templates.specialization",
    "advanced.metaprogramming.integral_constant"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/types/void_t.html"
  ]
}
*/

#include <cassert>
#include <type_traits>
#include <vector>

// 主模板的第二个类型形参未命名, 默认实参是 void.
// has_value_type 公开继承 std::false_type, 因此主模板实例的 value 为 false.
template <class T, class = void>
struct has_value_type : std::false_type {};

// C++17 的 std::void_t 将任意有效的类型参数包映射为 void.
// template <class...>
// using void_t = void;

// 匹配偏特化时, 先从第一个实参推导 T, 再将 T 代入 typename T::value_type.
// 若该嵌套类型有效且第二个实参为 void, 就选用此偏特化.
// 偏特化公开继承 std::true_type, 该偏特化实例的 value 为 true.
template <class T>
struct has_value_type<T, std::void_t<typename T::value_type>> : std::true_type {};

int main() {
    // 实例化 has_value_type<std::vector<int>, void>.
    // 偏特化中 T 推导为 std::vector<int>, T::value_type 是 int.
    // std::void_t<int> 就是 void, 与第二个实参匹配, 选用偏特化.
    static_assert(has_value_type<std::vector<int>>::value, "nested type exists");

    // 实例化 has_value_type<int, void>.
    // 偏特化中 T 推导为 int, 但 int 没有嵌套类型 value_type.
    // 替换失败 (SFINAE), 排除该偏特化, 使用主模板, value 为 false.
    static_assert(!has_value_type<int>::value, "fallback specialization");
}
