/* demo-meta
{
  "id": "basic.07_classes.encapsulation",
  "title": "类的封装与成员函数",
  "standard": "c++98",
  "section": "07_classes",
  "kind": "language",
  "tags": [
    "classes",
    "encapsulation"
  ],
  "prerequisites": [
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/classes.html"
  ]
}
*/

#include <cassert>

class Counter {
    int value_;
public:
    Counter() : value_(0) {}
    void increment() { ++value_; }
    int value() const { return value_; }
};

int main() {
    Counter counter;
    counter.increment();
    counter.increment();
    assert(counter.value() == 2);
}
