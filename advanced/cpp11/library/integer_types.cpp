/* demo-meta
{
  "id": "advanced.library.integer_types",
  "learned": true,
  "title": "可移植整数类型与最低位数",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "integer_types"
  ],
  "knowledge_points": [
    "cstdint 提供至少 N 位的整数类型",
    "numeric_limits 查询有效值位",
    "intmax_t 与 uintmax_t 容纳宽整数",
    "long long 的标准最低范围"
  ],
  "prerequisites": [
    "basic.16_utilities.numeric_limits",
    "advanced.type_system.type_aliases"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/types/integer.html"
  ]
}
*/

#include <cassert>
#include <cstdint>
#include <limits>

int main() {
    // least 表示至少达到指定位宽. Unsigned 至少 16 位, Signed 至少 32 位.
    using Unsigned = std::uint_least16_t;
    using Signed = std::int_least32_t;

    // 对整数类型, numeric_limits<T>::digits 给出有效值位数, 不含符号位.
    // Unsigned 至少有 16 个值位. 扣除符号位后, Signed 至少有 31 个值位, long long 至少有 63 个.
    static_assert(std::numeric_limits<Unsigned>::digits >= 16, "minimum value bits");
    static_assert(std::numeric_limits<Signed>::digits >= 31, "minimum signed value bits");
    static_assert(std::numeric_limits<long long>::digits >= 63, "long long minimum range");

    // 16 个无符号值位能表示 0 到 65535. 用 uintmax_t 保存 value, 数值保持不变.
    Unsigned value = 65535u;
    std::uintmax_t wide = value;
    assert(wide == 65535u);
    // 负数用有符号的 intmax_t 保存, signed_wide 仍为 -100000.
    Signed negative = -100000L;
    std::intmax_t signed_wide = negative;
    assert(signed_wide == -100000L);
}
