/* demo-meta
{
  "id": "basic.09_inheritance.slicing",
  "title": "按值复制基类产生切片",
  "standard": "c++98",
  "section": "09_inheritance",
  "kind": "language",
  "tags": [
    "inheritance",
    "slicing"
  ],
  "prerequisites": [
    "basic.07_classes.constructor"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/derived_class.html"
  ]
}
*/

#include <cassert>

struct Base {
    virtual ~Base() {}
    virtual int value() const { return 1; }
};
struct Derived : Base {
    virtual int value() const { return 2; }
};

int main() {
    Derived child;
    Base copy = child;
    const Base& reference = child;
    assert(copy.value() == 1);
    assert(reference.value() == 2);
}
