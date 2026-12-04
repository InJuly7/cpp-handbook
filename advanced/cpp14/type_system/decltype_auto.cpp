/* demo-meta
{
  "id": "advanced.type_system.decltype_auto",
  "learned": false,
  "title": "decltype(auto) 保留返回引用",
  "standard": "c++14",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "decltype_auto"
  ],
  "knowledge_points": [
    "decltype(auto) 采用 decltype 规则",
    " 带括号的左值返回引用",
    " auto 按值返回形成对照"
  ],
  "prerequisites": [
    "advanced.type_system.decltype",
    "advanced.type_system.return_deduction"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/auto.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

struct Box {
    int value;
};
auto copy(Box& box) { return (box.value); }
// decltype(auto) 对返回表达式使用 decltype 规则, 这里的括号保留左值引用.
decltype(auto) access(Box& box) { return (box.value); }
int main() {
    Box box{3};
    auto snapshot = copy(box);
    static_assert(std::is_same<decltype(access(box)), int&>::value, "reference preserved");
    access(box) = 7;
    assert(box.value == 7 && snapshot == 3);
}
