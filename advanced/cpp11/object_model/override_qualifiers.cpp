/* demo-meta
{
  "id": "advanced.object_model.override_qualifiers",
  "learned": false,
  "title": "虚函数重写的 cv 与引用限定",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "override_qualifiers"
  ],
  "knowledge_points": [
    "重写保留 const 和引用限定",
    "基类左值与右值接口分别动态分派",
    "override 在声明时检查重写关系",
    "override 可作为普通成员名称"
  ],
  "prerequisites": [
    "advanced.object_model.override_final",
    "advanced.object_model.value_categories"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/override.html"
  ]
}
*/

#include <cassert>
#include <utility>

struct Base {
    virtual ~Base() = default;
    virtual int read() const& { return 1; }
    virtual int take() && { return 2; }
};
struct Derived : Base {
    // 重写要求 const 和引用限定匹配; & 与 && 分别限定对象的左值和右值调用.
    int read() const& override { return 3; }
    int take() && override { return 4; }
    // int read() & override; 与基类的 const 限定不匹配.
};
struct Legacy {
    int override() const { return 5; }
};
int main() {
    Derived object;
    Base& base = object;
    Legacy legacy;
    assert(base.read() == 3);
    assert(std::move(base).take() == 4);
    assert(legacy.override() == 5);
}
