/* demo-meta
{
  "id": "advanced.object_model.forwarding_constructor_priority",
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
    "basic.09_inheritance.base_class"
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
    template<class T> explicit Base(T&&) : route(forwarded) {}
    Base(const Base&) : route(copied) {}
    Base(Base&&) noexcept : route(moved) {}
};
struct Derived : Base {
    Derived() : Base(0) {}
    Derived(const Derived& other) : Base(other) {}
    Derived(Derived&& other) : Base(std::move(other)) {}
};
int main() {
    Base original(0);
    const Base fixed(0);
    Base unexpected(original);
    Base copy(fixed);
    Base move(std::move(original));
    assert(unexpected.route == Base::forwarded);
    assert(copy.route == Base::copied && move.route == Base::moved);
    Derived source;
    Derived derived_copy(source);
    Derived derived_move(std::move(source));
    assert(derived_copy.route == Base::forwarded && derived_move.route == Base::forwarded);
}
