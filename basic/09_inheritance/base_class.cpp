/* demo-meta
{
  "id": "basic.09_inheritance.base_class",
  "learned": false,
  "title": "公有继承与基类初始化",
  "standard": "c++98",
  "section": "09_inheritance",
  "kind": "language",
  "tags": [
    "inheritance",
    "base_class"
  ],
  "prerequisites": [
    "basic.07_classes.constructor",
    "basic.04_functions.reference_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/derived_class.html"
  ],
  "knowledge_points": [
    "public 继承",
    "初始化基类",
    "派生类调用基类接口",
    "基类引用绑定派生对象"
  ]
}
*/

#include <cassert>

class Base {
    int value_;

   public:
    explicit Base(int value) : value_(value) {}
    int value() const { return value_; }
};
// 定义公有继承 Base 的派生类 Derived; Base 是基类.
class Derived : public Base {
   public:
    // 先用 Base(value) 初始化基类部分, 再构造派生类部分.
    explicit Derived(int value) : Base(value) {}
    int twice() const { return value() * 2; }
};

int main() {
    Derived object(4);
    // public 继承允许基类引用直接绑定派生对象的基类部分.
    const Base& base = object;
    assert(base.value() == 4 && object.twice() == 8);
}
