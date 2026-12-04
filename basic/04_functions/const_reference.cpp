/* demo-meta
{
  "id": "basic.04_functions.const_reference",
  "learned": false,
  "title": "常量引用参数",
  "standard": "c++98",
  "section": "04_functions",
  "kind": "language",
  "tags": [
    "functions",
    "const_reference"
  ],
  "prerequisites": [
    "basic.04_functions.reference_parameters",
    "basic.13_strings.string_operations"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/reference.html"
  ],
  "knowledge_points": [
    "const 引用形参",
    "接受已有字符串与临时字符串",
    "size() 查询长度"
  ]
}
*/

#include <cassert>
#include <string>

// const 引用只读访问原字符串, 也能绑定调用时生成的临时字符串.
unsigned int length(const std::string& text) { return static_cast<unsigned int>(text.size()); }

int main() {
    std::string text = "cat";
    unsigned int count = length(text);
    assert(count == 3 && text == "cat");
    // 字符串字面量先转换成临时 string, 在这次调用期间保持有效.
    count = length("hello");
    assert(count == 5);
}
