/* demo-meta
{
  "id": "basic.07_classes.static_member",
  "title": "静态数据与成员函数",
  "standard": "c++98",
  "section": "07_classes",
  "kind": "language",
  "tags": [
    "classes",
    "static_member"
  ],
  "prerequisites": [
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/static.html"
  ]
}
*/

#include <cassert>

class Ticket {
    static int issued_;
    int number_;
public:
    Ticket() : number_(++issued_) {}
    int number() const { return number_; }
    static int issued() { return issued_; }
};
int Ticket::issued_ = 0;

int main() {
    Ticket first;
    Ticket second;
    assert(first.number() == 1 && second.number() == 2);
    assert(Ticket::issued() == 2);
}
