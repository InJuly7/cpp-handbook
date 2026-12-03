/* demo-meta
{
  "id": "basic.18_language_topics.rtti",
  "title": "typeid 查询多态对象类型",
  "standard": "c++98",
  "section": "18_language_topics",
  "kind": "language",
  "tags": [
    "language_topics",
    "rtti"
  ],
  "prerequisites": [
    "basic.07_classes.struct"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/typeid.html"
  ]
}
*/

#include <cassert>
#include <typeinfo>

struct Base { virtual ~Base() {} };
struct Derived : Base {};

int main() {
    Derived child;
    const Base& base = child;
    assert(typeid(base) == typeid(Derived));
    assert(typeid(base) != typeid(Base));
}
