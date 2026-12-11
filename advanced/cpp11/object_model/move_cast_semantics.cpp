/* demo-meta
{
  "id": "advanced.object_model.move_cast_semantics",
  "learned": true,
  "title": "move 的转换与 const 拷贝回退",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "move_cast_semantics"
  ],
  "knowledge_points": [
    "move 只产生右值引用表达式",
    "转换本身保持对象状态",
    "remove_reference 和 static_cast 构造同类转换",
    "const 右值可匹配拷贝构造"
  ],
  "prerequisites": [
    "advanced.object_model.value_categories",
    "advanced.metaprogramming.type_traits",
    "advanced.type_system.auto_deduction",
    "advanced.object_model.noexcept"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/move.html"
  ]
}
*/

#include <cassert>
#include <type_traits>
#include <utility>

template <class T>
typename std::remove_reference<T>::type&& as_rvalue(T&& value) noexcept {
    // 从 T 去掉引用后加上 &&, 将 value 显式转换到该右值引用类型.
    return static_cast<typename std::remove_reference<T>::type&&>(value);
}
struct Item {
    int value;
    int route;
    explicit Item(int n) : value(n), route(0) {}
    Item(const Item& other) : value(other.value), route(1) {}
    Item(Item&& other) noexcept : value(other.value), route(2) { other.value = 0; }
};
int main() {
    Item original(7);
    // 转换本身只改变表达式类别, 原对象值仍为 7; 后续构造才实际移动.
    // 返回类型 Item&&, 调用表达式是将亡值, auto 推导为 Item
    auto&& cast = as_rvalue(original);
    static_assert(std::is_same<decltype(cast), Item&&>::value, "rvalue reference");
    assert(original.value == 7 && original.route == 0);
    Item moved(std::move(original));
    assert(moved.value == 7 && moved.route == 2);
    assert(original.value == 0);
    const Item fixed(9);
    static_assert(std::is_same<decltype(std::move(fixed)), const Item&&>::value, "const preserved");
    // const Item&& 无法绑定 Item&&
    // move 保留 const, 重载 const Item& 拷贝构造.
    Item copied(std::move(fixed));
    assert(copied.value == 9 && copied.route == 1 && fixed.value == 9);
}
