/* demo-meta
{
  "id": "basic.11_exceptions.stack_unwinding",
  "title": "异常展开与自动析构",
  "standard": "c++98",
  "section": "11_exceptions",
  "kind": "idiom",
  "tags": [
    "exceptions",
    "stack_unwinding"
  ],
  "prerequisites": [
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/raii.html"
  ]
}
*/

#include <cassert>

class Guard {
    bool& released_;
public:
    explicit Guard(bool& released) : released_(released) {}
    ~Guard() { released_ = true; }
};

int main() {
    bool released = false;
    bool caught = false;
    try {
        Guard guard(released);
        throw 7;
    } catch (int code) {
        caught = code == 7;
    }
    assert(caught && released);
}
