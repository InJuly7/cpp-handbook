/* demo-meta
{
  "id": "advanced.library.optional",
  "learned": false,
  "title": "optional 表示可缺失的值",
  "standard": "c++17",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "optional"
  ],
  "knowledge_points": [
    "空状态与有值状态",
    " value_or 提供回退",
    " emplace 构造值",
    " reset 回到空状态"
  ],
  "prerequisites": [
    "basic.08_lifetime.destructor"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/optional.html"
  ]
}
*/

#include <cassert>
#include <optional>

int main() {
    // optional 单独表示有值或空状态, value_or 在空状态下返回回退值.
    std::optional<int> value;
    assert(!value.has_value() && value.value_or(7) == 7);
    value.emplace(3);
    assert(value.has_value() && *value == 3);
    // reset 销毁已保存的值并恢复空状态, 与数值为 0 分开表示.
    value.reset();
    assert(value == std::nullopt);
}
