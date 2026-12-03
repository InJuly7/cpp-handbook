/* demo-meta
{
  "id": "basic.08_lifetime.raii",
  "title": "RAII 与禁止拷贝的资源所有者",
  "standard": "c++98",
  "section": "08_lifetime",
  "kind": "idiom",
  "tags": [
    "lifetime",
    "raii"
  ],
  "prerequisites": [
    "basic.07_classes.constructor"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/raii.html"
  ]
}
*/

#include <cassert>

class OwnedInt {
    int* value_;
    OwnedInt(const OwnedInt&);
    OwnedInt& operator=(const OwnedInt&);
public:
    explicit OwnedInt(int value) : value_(new int(value)) {}
    ~OwnedInt() { delete value_; }
    int get() const { return *value_; }
};

int main() {
    OwnedInt value(7);
    assert(value.get() == 7);
}
