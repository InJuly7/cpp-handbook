/* demo-meta
{
  "id": "advanced.object_model.move_copy_fallback",
  "learned": false,
  "title": "移动请求与拷贝构造回退",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "move_copy_fallback"
  ],
  "knowledge_points": [
    "缺少移动构造时右值可绑定 const 拷贝形参",
    "is_move_constructible 检查可构造性而非特定成员存在性",
    "显式删除移动构造可阻止回退",
    "隐式删除的默认移动构造具有不同的候选规则"
  ],
  "prerequisites": [
    "advanced.object_model.move_cast_semantics",
    "advanced.object_model.deleted_functions"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/move_constructor.html"
  ]
}
*/

#include <cassert>
#include <type_traits>
#include <utility>

struct CopyOnly {
    int route;
    CopyOnly() : route(0) {}
    CopyOnly(const CopyOnly&) : route(1) {}
};
struct Deleted {
    Deleted() = default;
    Deleted(const Deleted&) = default;
    Deleted(Deleted&&) = delete;
};
struct Holder {
    Deleted member;
};
int main() {
    // 此萃取查询能否从右值构造, 即使用的是 const 引用拷贝构造也会为 true.
    // 用 std::is_move_constructible<CopyOnly> 查询能否用 CopyOnly 右值构造对象.
    static_assert(std::is_move_constructible<CopyOnly>::value, "rvalue can be copied");
    static_assert(!std::is_move_constructible<Deleted>::value, "deleted candidate selected");
    // 因成员导致隐式删除的默认移动构造被忽略, Holder 仍可回退到拷贝.
    static_assert(std::is_move_constructible<Holder>::value, "deleted defaulted move is ignored");
    CopyOnly original;
    CopyOnly copied(std::move(original));
    Holder source;
    Holder result(std::move(source));
    (void)result;
    assert(copied.route == 1 && original.route == 0);
}
