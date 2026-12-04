/* demo-meta
{
  "id": "basic.09_inheritance.virtual_function",
  "learned": false,
  "title": "虚函数动态分派",
  "standard": "c++98",
  "section": "09_inheritance",
  "kind": "language",
  "tags": [
    "inheritance",
    "virtual_function"
  ],
  "prerequisites": [
    "basic.09_inheritance.base_class"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/virtual.html"
  ],
  "knowledge_points": [
    "virtual 成员函数",
    "派生类重写",
    "通过基类引用动态分派"
  ]
}
*/

#include <cassert>

class Base {
   public:
    virtual ~Base() {}
    virtual int value() const { return 1; }
};
class Derived : public Base {
   public:
    virtual int value() const { return 2; }
};

int main() {
    Derived object;
    const Base& base = object;
    // 通过基类引用调用虚函数, 实际选择 Derived 对应的实现.
    assert(base.value() == 2);
}
