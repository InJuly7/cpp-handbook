/* demo-meta
{
  "id": "basic.07_classes.this_pointer",
  "title": "this 指针与链式调用",
  "standard": "c++98",
  "section": "07_classes",
  "kind": "language",
  "tags": [
    "classes",
    "this_pointer"
  ],
  "prerequisites": [
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/this.html"
  ]
}
*/

#include <cassert>

class Counter {
    int value_;
public:
    Counter() : value_(0) {}
    Counter& add(int value) {
        this->value_ += value;
        return *this;
    }
    int value() const { return value_; }
};

int main() {
    Counter counter;
    counter.add(2).add(3);
    assert(counter.value() == 5);
}
