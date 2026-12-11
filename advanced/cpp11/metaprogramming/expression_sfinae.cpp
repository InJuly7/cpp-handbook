/* demo-meta
{
  "id": "advanced.metaprogramming.expression_sfinae",
  "learned": true,
  "title": "表达式 SFINAE 检测成员",
  "standard": "c++11",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "expression_sfinae"
  ],
  "knowledge_points": [
    "decltype 检查成员表达式",
    " 有效表达式保留候选",
    " 省略号重载提供回退"
  ],
  "prerequisites": [
    "advanced.metaprogramming.declval",
    "advanced.type_system.trailing_return",
    "advanced.metaprogramming.integral_constant"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/sfinae.html"
  ]
}
*/

#include <cassert>
#include <utility>
#include <type_traits>
#include <string>

// SFINAE 的读音近似 sfee-nay.
// SFINAE: 此例在返回类型的替换过程中表达式无效时, 移除此候选, 继续检查其他重载.
template <class T>
// std::declval<const T&>().size(): 检查能否在 const T 的左值上无参调用 .size()
// std::true_type{} 提供逗号表达式的结果类型, 左边合法时, 尾置返回类型为 std::true_type.
// 无效时此候选替换失败, 转向省略号回退.
// 声明 has_size, 用 decltype 查询逗号表达式的类型, 左操作数检查 size() 调用, 右操作数是 std::true_type{}.
// 这里只声明函数模板, 没有定义函数体.
auto has_size(int) -> decltype(std::declval<const T&>().size(), std::true_type{});
template <class T>
std::false_type has_size(...);
int main() {
    // 返回 decltype(std::true_type{}) --> std::true_type 类型,
    // 取 std::true_type::value
    static_assert(decltype(has_size<std::string>(0))::value, "has size");
    static_assert(!decltype(has_size<int>(0))::value, "no size");
}
