/* demo-meta
{
  "id": "basic.04_functions.const_reference",
  "learned": true,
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

// 形参 text 是 const std::string 类型的左值引用, 不能通过它修改所绑定的对象.
unsigned int length(const std::string& text) { return static_cast<unsigned int>(text.size()); }

int main() {
    std::string text = "cat";
    // 形参 text 绑定到实参类对象 text, 不复制字符串对象.
    unsigned int count = length(text);
    assert(count == 3 && text == "cat");
    // 字符串字面量先转换成临时 std::string 对象, 形参 text 绑定到该对象.
    // 临时对象在这次调用期间保持有效.
    count = length("hello");
    assert(count == 5);
}
