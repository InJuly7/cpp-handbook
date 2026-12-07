/* demo-meta
{
  "id": "advanced.object_model.move_if_noexcept_selection",
  "learned": false,
  "title": "按异常保证选择移动或拷贝",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "move_if_noexcept_selection"
  ],
  "knowledge_points": [
    "可能抛出的移动且可拷贝时返回 const 左值引用",
    "不抛出的移动返回右值引用",
    "仅能移动的类型仍选择右值引用",
    "直接构造验证选中的操作"
  ],
  "prerequisites": [
    "advanced.object_model.noexcept",
    "advanced.object_model.move_semantics",
    "advanced.type_system.decltype",
    "advanced.object_model.deleted_functions",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/move_if_noexcept.html"
  ]
}
*/

#include <cassert>
#include <type_traits>
#include <utility>

struct Risky {
    int route = 0;
    Risky() = default;
    Risky(const Risky&) : route(1) {}
    Risky(Risky&&) noexcept(false) : route(2) {}
};
struct Safe {
    int route = 0;
    Safe() = default;
    Safe(const Safe&) : route(1) {}
    Safe(Safe&&) noexcept : route(2) {}
};
struct MoveOnly {
    MoveOnly() = default;
    MoveOnly(const MoveOnly&) = delete;
    MoveOnly(MoveOnly&&) noexcept(false) {}
};
int main() {
    Risky risky;
    Safe safe;
    MoveOnly only;
    static_assert(std::is_same<decltype(std::move_if_noexcept(risky)), const Risky&>::value, "copy fallback");
    static_assert(std::is_same<decltype(std::move_if_noexcept(safe)), Safe&&>::value, "safe move");
    static_assert(std::is_same<decltype(std::move_if_noexcept(only)), MoveOnly&&>::value, "move only");
    // 可拷贝且移动可能抛出时给出 const 左值引用, 从而选择拷贝构造.
    // 用 std::move_if_noexcept(risky) 直接初始化 copied, 所得 const Risky& 匹配拷贝构造.
    Risky copied(std::move_if_noexcept(risky));
    // 移动承诺无异常时给出右值引用; 仅能移动的类型也保留右值路径.
    Safe moved(std::move_if_noexcept(safe));
    assert(copied.route == 1 && moved.route == 2);
}
