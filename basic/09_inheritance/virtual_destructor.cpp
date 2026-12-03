/* demo-meta
{
  "id": "basic.09_inheritance.virtual_destructor",
  "title": "通过基类指针析构",
  "standard": "c++98",
  "section": "09_inheritance",
  "kind": "language",
  "tags": [
    "inheritance",
    "virtual_destructor"
  ],
  "prerequisites": [
    "basic.07_classes.constructor"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/destructor.html"
  ]
}
*/

#include <cassert>

class Base {
public:
    virtual ~Base() {}
};
class Derived : public Base {
    bool& destroyed_;
public:
    explicit Derived(bool& destroyed) : destroyed_(destroyed) {}
    virtual ~Derived() { destroyed_ = true; }
};

int main() {
    bool destroyed = false;
    Base* object = new Derived(destroyed);
    delete object;
    assert(destroyed);
}
