/* demo-meta
{
  "id": "advanced.object_model.move_copy_fallback",
  "learned": true,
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

// 定义作用域枚举 Router, 用枚举项记录实际调用的构造函数.
enum class Router { default_constructed, copy };

struct CopyOnly {
    Router route = Router::default_constructed;
    CopyOnly() = default;
    // 显式声明了拷贝构造函数, 编译器就不会为 CopyOnly 隐式声明移动构造函数.
    CopyOnly(const CopyOnly&) : route(Router::copy) {}
};
struct Deleted {
    Router route = Router::default_constructed;
    Deleted() = default;
    Deleted(const Deleted&) : route(Router::copy) {}
    Deleted(Deleted&&) = delete;
};
struct Holder {
    Deleted member;
};

// 把 Holder 的成员拷贝展开为手写的构造函数.
struct ManualCopyHolder {
    Deleted member;
    // 默认初始化 member, 调用 Deleted().
    ManualCopyHolder() = default;
    // 用 other.member 初始化 member, 调用 Deleted(const Deleted&).
    ManualCopyHolder(const ManualCopyHolder& other) : member(other.member) {}

    /*
     * 错误用法, 不执行:
     * 手写移动构造时, member 的初始化会选中显式删除的 Deleted 移动构造函数.
     * GCC 14 诊断示例:
     * use of deleted function 'Deleted::Deleted(Deleted&&)'
     * ManualCopyHolder(ManualCopyHolder&& other) : member(std::move(other.member)) {}
     */
};
int main() {
    // 检查能否用 CopyOnly 的右值构造 CopyOnly 对象.
    // 右值可以绑定到 const CopyOnly&, 因此调用拷贝构造函数也能通过检查.
    // is_move_constructible 检查能否从右值构造对象, 并不保证实际调用移动构造函数.
    // 此处检查能否用 CopyOnly 的右值构造同类型对象, 即使实际调用的是拷贝构造函数.
    static_assert(std::is_move_constructible<CopyOnly>::value, "rvalue can be copied");
    CopyOnly original;
    assert(original.route == Router::default_constructed);
    CopyOnly copied(std::move(original));
    assert(copied.route == Router::copy);

    // Deleted 可以拷贝, 但传入右值时会选中显式删除的移动构造函数.
    static_assert(std::is_copy_constructible<Deleted>::value, "copy constructor is available");
    static_assert(!std::is_move_constructible<Deleted>::value, "deleted candidate selected");

    // Deleted 的移动构造不可用, 因此 Holder 的默认移动构造被定义为删除.
    // 重载决议忽略这个默认移动构造, 选中 Holder 的拷贝构造来拷贝 member.
    static_assert(std::is_move_constructible<Holder>::value, "deleted defaulted move is ignored");
    Holder source;
    assert(source.member.route == Router::default_constructed);
    Holder result(std::move(source));
    assert(result.member.route == Router::copy);

    ManualCopyHolder manual_source;
    ManualCopyHolder manual_result(manual_source);
    assert(manual_result.member.route == Router::copy);
}
