/* demo-meta
{
  "id": "advanced.type_system.trailing_return",
  "learned": false,
  "title": "尾置返回类型",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "trailing_return"
  ],
  "knowledge_points": [
    "auto 占位返回类型",
    " 箭头后的返回类型",
    " 在 decltype 中使用形参名"
  ],
  "prerequisites": [
    "advanced.type_system.decltype",
    "basic.10_templates.function_template",
    "advanced.type_system.auto_deduction",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/function.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

template <class A, class B>
// 尾置返回类型位于形参之后, 可使用 a, b 查询表达式 a + b 的类型.
// 定义函数模板 add, auto 占位, -> decltype(a + b) 给出尾置返回类型.
auto add(A a, B b) -> decltype(a + b) {
    return a + b;
}
int main() {
    static_assert(std::is_same<decltype(add(2, 0.5)), double>::value, "result type");
    assert(add(2, 0.5) == 2.5);
}
