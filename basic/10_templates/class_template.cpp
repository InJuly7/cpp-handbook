/* demo-meta
{
  "id": "basic.10_templates.class_template",
  "title": "类模板",
  "standard": "c++98",
  "section": "10_templates",
  "kind": "language",
  "tags": [
    "templates",
    "class_template"
  ],
  "prerequisites": [
    "basic.04_functions.overloading"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/class_template.html"
  ]
}
*/

#include <cassert>
#include <string>

template<class T>
class Box {
    T value_;
public:
    explicit Box(const T& value) : value_(value) {}
    const T& get() const { return value_; }
};

int main() {
    Box<int> number(7);
    Box<std::string> text("cat");
    assert(number.get() == 7 && text.get() == "cat");
}
