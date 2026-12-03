/* demo-meta
{
  "id": "basic.13_strings.string_search",
  "title": "string 查找与子串",
  "standard": "c++98",
  "section": "13_strings",
  "kind": "library",
  "tags": [
    "strings",
    "string_search"
  ],
  "prerequisites": [
    "basic.13_strings.string_operations"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/string/basic_string.html"
  ],
  "knowledge_points": [
    "find 与 npos",
    "substr 截取",
    "replace 替换",
    "erase 删除"
  ]
}
*/

#include <cassert>
#include <string>

int main() {
    std::string text("one,two,three");
    std::string::size_type comma = text.find(',');
    assert(comma == 3);
    std::string first = text.substr(0, comma);
    assert(first == "one");
    assert(text.find("four") == std::string::npos);
    text.replace(0, comma, "1");
    assert(text == "1,two,three");
    text.erase(1);
    assert(text == "1");
}
