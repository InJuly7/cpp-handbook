/* demo-meta
{
  "id": "advanced.object_model.inherited_constructors",
  "title": "继承构造函数",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "inherited_constructors"
  ],
  "knowledge_points": [
    "using Base::Base",
    " 复用基类带参构造",
    " 访问构造后的基类状态"
  ],
  "prerequisites": [
    "basic.09_inheritance.base_class"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/using_declaration.html"
  ]
}
*/

#include <cassert>

struct Base {
    int value;
    explicit Base(int number) : value(number) {}
};
struct Derived : Base { using Base::Base; };
int main() {
    Derived object(7);
    assert(object.value == 7);
}
