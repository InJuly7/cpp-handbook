/* demo-meta
{
  "id": "advanced.metaprogramming.expression_sfinae",
  "learned": false,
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

template <class T>
// size() 有效时逗号表达式产生 true_type; 无效时此候选替换失败, 转向省略号回退.
// 声明 has_size, 用 decltype 查询逗号表达式的类型, 左操作数检查 size() 调用, 右操作数是 std::true_type{}.
auto has_size(int) -> decltype(std::declval<const T&>().size(), std::true_type{});
template <class T>
std::false_type has_size(...);
int main() {
    static_assert(decltype(has_size<std::string>(0))::value, "has size");
    static_assert(!decltype(has_size<int>(0))::value, "no size");
}
