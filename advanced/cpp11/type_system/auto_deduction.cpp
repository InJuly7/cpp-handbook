/* demo-meta
{
  "id": "advanced.type_system.auto_deduction",
  "learned": true,
  "title": "auto 类型推导",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "auto_deduction"
  ],
  "knowledge_points": [
    "auto 按初始化表达式推导",
    " 按值推导去掉顶层 const",
    " auto& 保留引用"
  ],
  "prerequisites": [
    "basic.01_values.constants",
    "basic.04_functions.reference_parameters",
    "advanced.type_system.decltype",
    "advanced.constant_evaluation.static_assert",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/auto.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

int main() {
    const int source = 7;
    // auto 按初始化表达式推导值类型, auto& 则保留所绑定对象的 const.
    // 用 source 按值推导并初始化 copy, 去掉自身的 const, 得到 int;
    // 用 auto& 定义 alias, 绑定到 source, 得到 const int&.
    auto copy = source;
    auto& alias = source;
    static_assert(std::is_same<decltype(copy), int>::value, "value type");
    static_assert(std::is_same<decltype(alias), const int&>::value, "reference type");
    // decltype(copy) != const int
    copy = 9;
    assert(source == 7 && copy == 9);
}
