/* demo-meta
{
  "id": "advanced.constant_evaluation.constexpr_pointers",
  "title": "constexpr 指针与引用",
  "standard": "c++11",
  "section": "constant_evaluation",
  "kind": "language",
  "tags": [
    "constant_evaluation",
    "constexpr_pointers"
  ],
  "knowledge_points": [
    "静态存储期对象地址作为常量表达式",
    "constexpr 指针本身为 const",
    "所指对象可独立限定 const",
    "常量表达式引用绑定已有对象"
  ],
  "prerequisites": [
    "advanced.constant_evaluation.constexpr_function",
    "basic.06_pointers.pointer_const"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/constant_expression.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

int changing = 3;
constexpr int* writable = &changing;
constexpr int fixed = 7;
constexpr const int* view = &fixed;
constexpr const int& alias = fixed;
int main() {
    static_assert(std::is_same<decltype(writable), int* const>::value, "constant pointer");
    static_assert(*view == 7 && alias == 7, "constant object access");
    *writable = 5;
    assert(changing == 5);
}
