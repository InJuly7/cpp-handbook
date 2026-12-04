/* demo-meta
{
  "id": "advanced.type_system.return_deduction",
  "learned": false,
  "title": "函数返回类型推导",
  "standard": "c++14",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "return_deduction"
  ],
  "knowledge_points": [
    "auto 返回类型由 return 推导",
    " 模板实例分别推导结果",
    " 按值返回去掉引用"
  ],
  "prerequisites": [
    "advanced.type_system.auto_deduction",
    "basic.10_templates.function_template"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/auto.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

template <class T>
// C++14 可直接从 return 表达式推导 auto 返回类型, 每个模板实例分别推导.
auto twice(T value) {
    return value + value;
}
int main() {
    static_assert(std::is_same<decltype(twice(3)), int>::value, "integer result");
    static_assert(std::is_same<decltype(twice(0.5)), double>::value, "floating result");
    assert(twice(3) == 6 && twice(0.5) == 1.0);
}
