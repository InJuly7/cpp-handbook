/* demo-meta
{
  "id": "basic.07_classes.static_member",
  "learned": true,
  "title": "静态数据与成员函数",
  "standard": "c++98",
  "section": "07_classes",
  "kind": "language",
  "tags": [
    "classes",
    "static_member"
  ],
  "prerequisites": [
    "basic.07_classes.constructor",
    "basic.02_operators.assignment_increment"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/static.html"
  ],
  "knowledge_points": [
    "所有对象共享静态成员",
    "类外定义静态数据",
    "静态成员函数"
  ]
}
*/

#include <cassert>

class Ticket {
    // 声明 int 类型的静态数据成员 issued_.
    // 静态数据成员由所有 Ticket 对象共享, number_ 则各对象独有.
    static int issued_;
    int number_;

   public:
    Ticket() : number_(++issued_) {}
    int number() const { return number_; }
    // 定义无形参且返回 int 的静态成员函数 issued.
    static int issued() { return issued_; }
};
// 在类外定义并初始化这份共享数据.
int Ticket::issued_ = 0;

int main() {
    Ticket first;
    Ticket second;
    assert(first.number() == 1 && second.number() == 2);
    // 静态成员函数可以通过类名加 :: 调用, 不需要创建对象.
    assert(Ticket::issued() == 2);
}
