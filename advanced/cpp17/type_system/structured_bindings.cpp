/* demo-meta
{
  "id": "advanced.type_system.structured_bindings",
  "learned": true,
  "title": "结构化绑定",
  "standard": "c++17",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "structured_bindings"
  ],
  "knowledge_points": [
    "按值拆解 pair",
    " 引用绑定原对象成员",
    " 通过绑定名修改原对象"
  ],
  "prerequisites": [
    "advanced.type_system.auto_deduction",
    "basic.16_utilities.pair"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/structured_binding.html"
  ]
}
*/

#include <cassert>
#include <utility>
#include <string>

int main() {
    std::pair<int, std::string> item{3, "cat"};
    // 按值拆解先保存 pair 副本;
    auto [count, name] = item;
    // 加 & 后绑定原 pair 的成员, 修改会写回原对象. 还可以 const auto& 绑定只读对象
    auto& [stored_count, stored_name] = item;
    stored_count = 7;
    stored_name = "dog";
    assert(count == 3 && name == "cat");
    assert(item.first == 7 && item.second == "dog");
}
