/* demo-meta
{
  "id": "advanced.metaprogramming.conditional_type",
  "learned": true,
  "title": "conditional 编译期选择类型",
  "standard": "c++11",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "conditional_type"
  ],
  "knowledge_points": [
    "布尔条件选择两种类型",
    " 通过 type 取得结果",
    " 验证两个选择分支"
  ],
  "prerequisites": [
    "advanced.type_system.type_aliases",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/types/conditional.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

template <bool Wide>
// 条件为 true 选择第一个类型 double, 为 false 选择第二个类型 int.
// 定义别名模板 Number, 用 std::conditional<Wide, double, int>::type 取得所选类型.
using Number = typename std::conditional<Wide, double, int>::type;
int main() {
    static_assert(std::is_same<Number<true>, double>::value, "wide choice");
    static_assert(std::is_same<Number<false>, int>::value, "narrow choice");
    Number<true> value = 0.5;
    // Number<false> 是 int, 显式转换会舍去 0.5 的小数部分.
    Number<false> value_ = static_cast<Number<false>>(0.5);
    assert(value == 0.5);
    assert(value_ == 0);
}
