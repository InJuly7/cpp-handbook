/* demo-meta
{
  "id": "basic.07_classes.out_of_class_members",
  "learned": false,
  "title": "类外定义成员函数",
  "standard": "c++98",
  "section": "07_classes",
  "kind": "language",
  "tags": [
    "classes",
    "out_of_class_members"
  ],
  "knowledge_points": [
    "类内声明构造函数和成员函数",
    "用作用域限定符定义成员",
    "const 声明与定义保持一致"
  ],
  "prerequisites": [
    "basic.07_classes.constructor",
    "basic.07_classes.const_member"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/member_functions.html"
  ]
}
*/

#include <cassert>

class Meter {
    int value_;

   public:
    explicit Meter(int value);
    void add(int amount);
    int value() const;
};
// 用限定名 Meter::Meter 在类外定义构造函数, 随后定义 add 和 value 成员函数.
// 类外定义使用 类名::成员名, const 限定与类内声明一致.
Meter::Meter(int value) : value_(value) {}
void Meter::add(int amount) { value_ += amount; }
int Meter::value() const { return value_; }
int main() {
    Meter meter(3);
    meter.add(4);
    assert(meter.value() == 7);
}
