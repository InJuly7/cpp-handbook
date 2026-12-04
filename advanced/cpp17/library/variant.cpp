/* demo-meta
{
  "id": "advanced.library.variant",
  "learned": false,
  "title": "variant 保存多种候选类型",
  "standard": "c++17",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "variant"
  ],
  "knowledge_points": [
    "monostate 作为初始状态",
    " 按类型赋值切换候选",
    " holds_alternative 查询",
    " get_if 安全访问"
  ],
  "prerequisites": [
    "advanced.type_system.nullptr",
    "basic.13_strings.string_operations"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/variant.html"
  ]
}
*/

#include <cassert>
#include <variant>
#include <string>

int main() {
    // variant 每次保存一个候选类型, 默认构造这里的首个 monostate 作为初始状态.
    std::variant<std::monostate, int, std::string> value;
    assert(std::holds_alternative<std::monostate>(value));
    value = 3;
    assert(std::get<int>(value) == 3);
    value = std::string("cat");
    // get_if 在当前类型匹配时返回指针, 类型不匹配时返回 nullptr.
    const std::string* text = std::get_if<std::string>(&value);
    assert(text != nullptr && *text == "cat");
    assert(std::get_if<int>(&value) == nullptr);
}
