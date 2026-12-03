/* demo-meta
{
  "id": "basic.13_strings.string_operations",
  "title": "string 构造访问与拼接",
  "standard": "c++98",
  "section": "13_strings",
  "kind": "library",
  "tags": [
    "strings",
    "string_operations"
  ],
  "prerequisites": [
    "basic.05_arrays.c_string"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/string/basic_string.html"
  ]
}
*/

#include <cassert>
#include <string>

int main() {
    std::string text("cat");
    text += "s";
    assert(text.size() == 4 && text[0] == 'c');
    text[0] = 'b';
    assert(text == "bats");
    std::string repeated(3, 'x');
    assert(repeated == "xxx");
    assert(!text.empty());
}
