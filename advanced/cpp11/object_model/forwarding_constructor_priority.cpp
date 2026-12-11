/* demo-meta
{
  "id": "advanced.object_model.forwarding_constructor_priority",
  "learned": true,
  "title": "转发构造函数与拷贝移动的竞争",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "forwarding_constructor_priority"
  ],
  "knowledge_points": [
    "非 const 左值可优先匹配转发构造函数",
    "const 左值使普通拷贝构造优先",
    "同类型右值选择移动构造",
    "派生对象到基类的转换可输给精确匹配"
  ],
  "prerequisites": [
    "advanced.object_model.member_templates_special_members",
    "basic.09_inheritance.base_class",
    "advanced.object_model.forwarding_overload_priority",
    "advanced.object_model.noexcept"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/overload_resolution.html"
  ]
}
*/

#include <cassert>
#include <utility>

struct Base {
    enum Route { copied, moved, forwarded };
    Route route;
    template <class T>
    explicit Base(T&&) : route(forwarded) {}
    Base(const Base&) : route(copied) {}
    Base(Base&&) noexcept : route(moved) {}
};
struct Derived : Base {
    Derived() : Base(0) {}
    Derived(const Derived& other) : Base(other) {}
    Derived(Derived&& other) : Base(std::move(other)) {}
};
int main() {
    // T 推导为: int, 重载为 Base(T&&)
    Base original(0);
    const Base fixed(0);
    // 非 const 左值精确匹配 T&&, 比需要添加 const 的拷贝构造更合适.
    // 用非 const 左值 original 直接初始化 unexpected, 选中 Base 的转发构造函数.
    // 重载为 Base(T&&) T 推导为: Base&, 引用折叠 (Base&)&& --> Base&
    Base unexpected(original);
    assert(unexpected.route == Base::forwarded);
    // 重载为 Base(const Base&)
    Base copy(fixed);
    assert(copy.route == Base::copied);
    // 重载为 Base(Base&&)
    Base move(std::move(original));
    assert(move.route == Base::moved);

    Derived source;
    assert(source.route == Base::forwarded);
    // 基类初始化接收 Derived 时, 转发模板精确匹配, 优于派生到基类的转换, 重载选择 Base(T&&)
    // Derived 拷贝构造执行 Base(other), other 是 const Derived 左值.
    // T 推导为 const Derived&, 形参折叠为 const Derived&.
    Derived derived_copy(source);
    // Derived 移动构造执行 Base(std::move(other)), 实参是 Derived 右值.
    // T 推导为 Derived, 形参为 Derived&&.
    Derived derived_move(std::move(source));
    assert(derived_copy.route == Base::forwarded && derived_move.route == Base::forwarded);
}
