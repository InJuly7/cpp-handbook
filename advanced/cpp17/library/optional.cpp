/* demo-meta
{
  "id": "advanced.library.optional",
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
    std::optional<int> value;
    assert(!value.has_value() && value.value_or(7) == 7);
    value.emplace(3);
    assert(value.has_value() && *value == 3);
    value.reset();
    assert(value == std::nullopt);
}
