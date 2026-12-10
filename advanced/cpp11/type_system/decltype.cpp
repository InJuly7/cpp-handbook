/* demo-meta
{
  "id": "advanced.type_system.decltype",
  "learned": true,
  "title": "decltype 与表达式类型",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "decltype"
  ],
  "knowledge_points": [
    "decltype 查询类型",
    " 未加括号的名字保留声明类型",
    " 左值表达式产生引用类型"
  ],
  "prerequisites": [
    "basic.04_functions.reference_parameters",
    "advanced.constant_evaluation.static_assert",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/decltype.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

int main() {
    int value = 3;
    // 用 decltype(value) 取得 value 的声明类型 int, 定义并初始化 copy.
    // 未加括号的名字取声明类型;
    decltype(value) copy = value;
    // (value) 作为左值表达式使 decltype 产生 int&.
    // 用 decltype((value)) 取得 int&, 定义 alias 并绑定到 value.
    decltype((value)) alias = value;
    static_assert(std::is_same<decltype(copy), int>::value, "declared type");
    static_assert(std::is_same<decltype(alias), int&>::value, "lvalue expression");
    alias = 8;
    assert(value == 8 && copy == 3);
}
