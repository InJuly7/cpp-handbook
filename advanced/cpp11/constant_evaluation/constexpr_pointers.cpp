/* demo-meta
{
  "id": "advanced.constant_evaluation.constexpr_pointers",
  "learned": true,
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
    "basic.06_pointers.pointer_const",
    "advanced.type_system.decltype",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/constant_expression.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

int changing = 3;
// constexpr 固定指针本身的值, 所指 int 仍可修改; 静态对象地址可作初值.
// 定义指向 int 的 constexpr 指针 writable, 用 changing 的地址初始化它.
constexpr int* writable = &changing;
constexpr int fixed = 7;
// 所指对象是否只读由 const int 决定, 与指针本身的 constexpr 分开.
constexpr const int* view = &fixed;
// 定义 constexpr const int 左值引用 alias, 绑定到 fixed.
constexpr const int& alias = fixed;
int main() {
    static_assert(std::is_same<decltype(writable), int* const>::value, "constant pointer");
    static_assert(std::is_same<decltype(view), const int* const>::value, "constant pointer to const int");
    static_assert(std::is_same<decltype(fixed), const int>::value, "constant int");
    static_assert(std::is_same<decltype(alias), const int&>::value, "lvalue reference to const int");
    *writable = 5;
    assert(changing == 5);
    static_assert(*view == 7 && alias == 7, "constant object access");

}
