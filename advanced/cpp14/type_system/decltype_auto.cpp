/* demo-meta
{
  "id": "advanced.type_system.decltype_auto",
  "learned": true,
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

// copy 按值返回, 即使给 box.value 加上括号, auto 仍推导为 int.
auto copy(Box& box) { return (box.value); }

// access 用 decltype(auto) 推导返回类型. (box.value) 是左值, 因此返回 int&.
// 去掉括号后, decltype(box.value) 取成员的声明类型 int.
decltype(auto) access(Box& box) { return (box.value); }

int main() {
    Box box{3};
    auto snapshot = copy(box);
    static_assert(std::is_same<decltype(access(box)), int&>::value, "reference preserved");
    // 通过 access 返回的引用把 box.value 改为 7, snapshot 仍是先前复制的 3.
    access(box) = 7;
    assert(box.value == 7 && snapshot == 3);
}
