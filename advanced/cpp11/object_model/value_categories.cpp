/* demo-meta
{
  "id": "advanced.object_model.value_categories",
  "learned": false,
  "title": "具名右值引用的值类别",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "value_categories"
  ],
  "knowledge_points": [
    "右值引用绑定临时值",
    "具名右值引用表达式是左值",
    "std::move 生成右值表达式",
    "重载验证表达式类别"
  ],
  "prerequisites": [
    "advanced.type_system.decltype",
    "advanced.object_model.move_semantics",
    "advanced.object_model.rvalue_references",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/value_category.html"
  ]
}
*/

#include <cassert>
#include <type_traits>
#include <utility>

int category(int&) { return 1; }
int category(int&&) { return 2; }
int main() {
    // 定义 int 右值引用 named, 绑定到由 7 实体化的临时 int 对象.
    int&& named = 7;
    static_assert(std::is_same<decltype(named), int&&>::value, "declared reference type");
    static_assert(std::is_same<decltype((named)), int&>::value, "named expression is an lvalue");
    // 引用声明为 int&&, 但有名字的 named 表达式是左值; std::move 才产生将亡值.
    assert(category(named) == 1);
    assert(category(std::move(named)) == 2);
    assert(category(3) == 2);
}
