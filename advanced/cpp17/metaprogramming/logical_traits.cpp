/* demo-meta
{
  "id": "advanced.metaprogramming.logical_traits",
  "learned": false,
  "title": "逻辑类型萃取与短路实例化",
  "standard": "c++17",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "logical_traits"
  ],
  "knowledge_points": [
    "conjunction 组合类型条件",
    " disjunction 与 negation",
    " 短路避免查询后续未定义类型"
  ],
  "prerequisites": [
    "advanced.metaprogramming.integral_constant",
    "advanced.metaprogramming.type_traits"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/types/conjunction.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

struct Incomplete;
int main() {
    using All = std::conjunction<std::is_integral<int>, std::is_signed<int>>;
    using Any = std::disjunction<std::false_type, std::true_type>;
    // 前项为 false 时短路, 无需查询后续 Incomplete::value.
    using Guard = std::conjunction<std::false_type, Incomplete>;
    static_assert(All::value, "all predicates");
    static_assert(Any::value, "any predicate");
    static_assert(std::negation<std::false_type>::value, "negated predicate");
    static_assert(!Guard::value, "short-circuit instantiation");
}
