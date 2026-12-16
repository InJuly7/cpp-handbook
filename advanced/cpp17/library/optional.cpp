/* demo-meta
{
  "id": "advanced.library.optional",
  "learned": true,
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
    // 默认初始化 std::optional<int> 对象 value, 此时它没有保存任何 int.
    std::optional<int> value;
    // 7 是回退值(fallback value), 即没有值时返回的备用值.
    // value_or(7) 只返回 7, 不会把 7 存入 value.
    assert(!value.has_value() && value.value_or(7) == 7);

    // 调用 value.emplace(3), 在 value 内直接构造值为 3 的 int.
    value.emplace(3);
    // 有值时, value_or(7) 返回已保存的 3.
    assert(value.value_or(7) == 3);
    // 先用 has_value() 确认有值, 再用 *value 访问保存的整数.
    assert(value.has_value() && *value == 3);

    // 调用 value.reset() 销毁已保存的 3, 恢复空状态.
    value.reset();
    // std::nullopt 表示空状态, 检查 value 是否为空.
    assert(value == std::nullopt);
    assert(!value.has_value());
}
