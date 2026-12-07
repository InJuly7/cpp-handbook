/* demo-meta
{
  "id": "advanced.object_model.rvalue_references",
  "learned": false,
  "title": "右值引用绑定临时对象",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "rvalue_reference"
  ],
  "knowledge_points": [
    "T&& 声明右值引用",
    "右值引用可绑定临时对象",
    "直接绑定延长所绑定临时对象的生命周期"
  ],
  "prerequisites": [
    "basic.04_functions.reference_parameters",
    "basic.04_functions.const_reference",
    "basic.13_strings.string_operations"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/reference.html",
    "https://en.cppreference.com/w/cpp/language/reference_initialization.html"
  ]
}
*/

#include <cassert>
#include <string>

int main() {
    // 定义 std::string 的右值引用 text, 直接绑定到临时字符串.
    // 该临时字符串在 text 的作用域内继续存活, 并可通过 text 修改.
    std::string&& text = std::string("oak");
    text += " tree";
    assert(text == "oak tree");
}
