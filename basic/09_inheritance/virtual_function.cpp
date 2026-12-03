/* demo-meta
{
  "id": "basic.09_inheritance.virtual_function",
  "title": "虚函数动态分派",
  "standard": "c++98",
  "section": "09_inheritance",
  "kind": "language",
  "tags": [
    "inheritance",
    "virtual_function"
  ],
  "prerequisites": [
    "basic.07_classes.constructor"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/virtual.html"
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
    assert(base.value() == 2);
}
