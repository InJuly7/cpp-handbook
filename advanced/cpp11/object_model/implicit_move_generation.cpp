/* demo-meta
{
  "id": "advanced.object_model.implicit_move_generation",
  "title": "隐式移动生成与析构声明",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "implicit_move_generation"
  ],
  "knowledge_points": [
    "无特殊成员声明时生成移动",
    "用户声明析构函数抑制隐式移动",
    "default 显式恢复成员移动",
    "声明移动构造抑制另一个移动和拷贝操作"
  ],
  "prerequisites": [
    "advanced.object_model.defaulted_functions",
    "advanced.library.unique_ptr"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/move_constructor.html"
  ]
}
*/

#include <cassert>
#include <memory>
#include <type_traits>
#include <utility>

struct Implicit { std::unique_ptr<int> value{new int(4)}; };
struct Suppressed {
    std::unique_ptr<int> value;
    ~Suppressed() = default;
};
struct Restored {
    std::unique_ptr<int> value{new int(8)};
    Restored() = default;
    ~Restored() = default;
    Restored(Restored&&) = default;
    Restored& operator=(Restored&&) = default;
};
struct OneMove {
    OneMove() = default;
    OneMove(OneMove&&) = default;
};
int main() {
    static_assert(std::is_move_constructible<Implicit>::value, "implicit move");
    static_assert(!std::is_copy_constructible<Implicit>::value, "unique ownership");
    static_assert(!std::is_move_constructible<Suppressed>::value, "destructor suppresses move");
    static_assert(!std::is_copy_constructible<OneMove>::value, "move deletes implicit copy");
    static_assert(!std::is_move_assignable<OneMove>::value, "other move not generated");
    Implicit first;
    Implicit second(std::move(first));
    Restored source;
    Restored target(std::move(source));
    assert(!first.value && *second.value == 4);
    assert(!source.value && *target.value == 8);
}
