/* demo-meta
{
  "id": "basic.07_classes.const_member",
  "title": "const 成员函数",
  "standard": "c++98",
  "section": "07_classes",
  "kind": "language",
  "tags": [
    "classes",
    "const_member"
  ],
  "prerequisites": [
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/member_functions.html"
  ]
}
*/

#include <cassert>

class Value {
    int data_;
public:
    explicit Value(int data) : data_(data) {}
    int get() const { return data_; }
    void set(int data) { data_ = data; }
};

int main() {
    Value mutable_value(3);
    mutable_value.set(5);
    const Value fixed(7);
    assert(mutable_value.get() == 5);
    assert(fixed.get() == 7);
}
