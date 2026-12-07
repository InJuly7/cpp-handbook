/* demo-meta
{
  "id": "basic.18_language_topics.rtti",
  "learned": true,
  "title": "typeid 查询多态对象类型",
  "standard": "c++98",
  "section": "18_language_topics",
  "kind": "language",
  "tags": [
    "language_topics",
    "rtti"
  ],
  "prerequisites": [
    "basic.09_inheritance.virtual_function"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/typeid.html"
  ],
  "knowledge_points": [
    "typeid 查询多态对象动态类型",
    "type_info 比较",
    "基类引用保留派生类型"
  ]
}
*/

#include <cassert>
#include <typeinfo>

struct Base {
    virtual ~Base() {}
};
struct Derived : Base {};

int main() {
    Derived child;
    const Base& base = child;
    // 用 typeid(base) 查询类型信息, 与 typeid(Derived) 的类型信息比较.
    // 对多态对象的引用使用 typeid, 查询到实际对象的动态类型.
    assert(typeid(base) == typeid(Derived));
    assert(typeid(base) != typeid(Base));
    const std::type_info& actual = typeid(child);
    const std::type_info& expected = typeid(Base);
    assert(actual != expected);
}
