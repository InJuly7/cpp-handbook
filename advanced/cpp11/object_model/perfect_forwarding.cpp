/* demo-meta
{
  "id": "advanced.object_model.perfect_forwarding",
  "learned": true,
  "title": "完美转发保持值类别",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "perfect_forwarding"
  ],
  "knowledge_points": [
    "转发引用接收实参",
    " std::forward 保留左值与右值",
    " 重载验证转发结果"
  ],
  "prerequisites": [
    "advanced.object_model.forwarding_references",
    "basic.04_functions.overloading"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/forward.html"
  ]
}
*/

#include <cassert>
#include <type_traits>
#include <utility>

int category(int&) { return 1; }
int category(int&&) { return 2; }
template <class T>
// 有名字的 value 表达式本身是左值;
// forward<T> 按原实参类别转发给重载.
int relay(T&& value) {
    // 将 std::forward<T>(value) 作为实参调用 category, 返回所选重载的结果.
    return category(std::forward<T>(value));
}
int main() {
    int value = 3;
    int&& value_ = 10;
    static_assert(std::is_same<decltype(std::forward<int>(value_)), int&&>::value, "std::forward<int> should return int&&");
    assert(relay(value) == 1);
    assert(relay(std::move(value_)) == 2);
    assert(relay(3) == 2);
}
