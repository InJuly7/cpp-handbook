/* demo-meta
{
  "id": "basic.08_lifetime.copy_assignment",
  "title": "拷贝赋值与自赋值",
  "standard": "c++98",
  "section": "08_lifetime",
  "kind": "language",
  "tags": [
    "lifetime",
    "copy_assignment"
  ],
  "prerequisites": [
    "basic.07_classes.constructor"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/as_operator.html"
  ]
}
*/

#include <cassert>

class Value {
    int data_;
public:
    explicit Value(int data) : data_(data) {}
    Value& operator=(const Value& other) {
        data_ = other.data_;
        return *this;
    }
    int get() const { return data_; }
};

int main() {
    Value a(3);
    Value b(8);
    a = b;
    assert(a.get() == 8);
    const Value& alias = a;
    a = alias;
    assert(a.get() == 8);
}
