/* demo-meta
{
  "id": "advanced.type_system.explicit_numeric_initializer",
  "learned": false,
  "title": "显式数值初始化控制 auto 结果",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "explicit_numeric_initializer"
  ],
  "knowledge_points": [
    "static_cast 明确选择目标类型",
    "浮点转整数在可表示范围内截断",
    "auto 使用转换后的表达式类型"
  ],
  "prerequisites": [
    "advanced.type_system.auto_deduction",
    "basic.02_operators.conversions",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/auto.html"
  ]
}
*/

#include <cassert>
#include <type_traits>
#include <vector>

int main() {
    // 先用显式转换选择想要的类型, 再让 auto 从转换结果推导变量类型.
    // 将 double 字面量 0.125 显式转换为 float, 用结果推导并初始化 tolerance.
    auto tolerance = static_cast<float>(0.125);
    static_assert(std::is_same<decltype(tolerance), float>::value, "chosen precision");
    std::vector<int> values{10, 20, 30, 40};
    const double position = 0.625;
    // 将 position * values.size() 显式转换为 std::vector<int>::size_type, 用结果初始化 index.
    auto index = static_cast<std::vector<int>::size_type>(position * values.size());
    static_assert(std::is_same<decltype(index), std::vector<int>::size_type>::value, "index type");
    assert(tolerance == 0.125f && index == 2 && values[index] == 30);
}
