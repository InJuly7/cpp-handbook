/* demo-meta
{
  "id": "basic.09_inheritance.nonvirtual_hiding",
  "learned": false,
  "title": "非虚成员隐藏与静态类型",
  "standard": "c++98",
  "section": "09_inheritance",
  "kind": "language",
  "tags": [
    "inheritance",
    "nonvirtual_hiding"
  ],
  "knowledge_points": [
    "派生类同名非虚成员隐藏基类成员",
    "按表达式的静态类型选择非虚函数",
    "用限定名访问基类实现"
  ],
  "prerequisites": [
    "basic.09_inheritance.base_class"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/derived_class.html"
  ]
}
*/

#include <cassert>

struct Base {
    int value() const { return 2; }
};
struct Derived : Base {
    int value() const { return 5; }
};
int main() {
    Derived object;
    const Base& view = object;
    assert(object.value() == 5);
    // 非虚函数按表达式的静态类型选择, view 的类型为 const Base&.
    assert(view.value() == 2);
    // 限定 Base:: 可在派生对象上显式选择被隐藏的基类函数.
    assert(object.Base::value() == 2);
}
