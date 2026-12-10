/* demo-meta
{
  "id": "advanced.object_model.inherited_constructors",
  "learned": false,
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
struct Derived : Base {
    // 在 Derived 中用 using Base::Base 继承基类构造函数, 可直接用相应实参初始化 Derived.
    using Base::Base;
};
int main() {
    // 注意默认构造函数是所有类都有,
    // 不要把基类和派生类都有的默认构造函数当成派生类继承基类
    Derived object(7);
    assert(object.value == 7);
}
