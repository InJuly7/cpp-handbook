/* demo-meta
{
  "id": "advanced.library.variant",
  "learned": true,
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
    // std::variant 可以让一个变量保存多种不同类型的值,但同一时刻只保存其中一种候选类型
    // 默认构造时,variant 会初始化第一个候选类型 std::monostate 空占位类型,表示暂时没有实际数据
    std::variant<std::monostate, int, std::string> value;
    // std::holds_alternative<T>(value) 判断 value 当前保存的是否 T 类型的对象
    assert(std::holds_alternative<std::monostate>(value));
    // value 内部保存的对象从 std::monostate 切换为 int
    value = 3;
    assert(std::get<int>(value) == 3);
    value = std::string("cat");
    // get_if 在当前类型匹配时返回指针, 类型不匹配时返回 nullptr.
    const std::string* text = std::get_if<std::string>(&value);
    assert(text != nullptr && *text == "cat");
    assert(std::get_if<int>(&value) == nullptr);
}
