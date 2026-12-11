/* demo-meta
{
  "id": "advanced.object_model.override_qualifiers",
  "learned": true,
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
    "advanced.object_model.value_categories",
    "advanced.object_model.ref_qualified_access"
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
    // 重写要求 const 和引用限定匹配.
    // 以 const& 限定重写 read,
    int read() const& override { return 3; }
    // 以 && 限定重写 take
    int take() && override { return 4; }
    /*
     * 错误用法, 不执行:
     * read 缺少基类接口的 const 限定, 因而没有重写目标, 不能标记 override.
     * GCC 14 诊断示例:
     * 'int Derived::read() &' marked 'override', but does not override
     * int read() & override;
     */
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
