/* demo-meta
{
  "id": "basic.04_functions.const_reference",
  "title": "常量引用参数",
  "standard": "c++98",
  "section": "04_functions",
  "kind": "language",
  "tags": [
    "functions",
    "const_reference"
  ],
  "prerequisites": [
    "basic.01_values.variables"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/reference.html"
  ]
}
*/

#include <cassert>
#include <string>

unsigned int length(const std::string& text) {
    return static_cast<unsigned int>(text.size());
}

int main() {
    std::string text = "cat";
    unsigned int count = length(text);
    assert(count == 3 && text == "cat");
    count = length("hello");
    assert(count == 5);
}
