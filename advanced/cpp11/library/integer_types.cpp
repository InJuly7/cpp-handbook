/* demo-meta
{
  "id": "advanced.library.integer_types",
  "learned": false,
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
    // leastN 类型保证至少 N 位, 实际可表示范围仍用 numeric_limits 查询.
    // 将至少 16 位的无符号整数类型 std::uint_least16_t 命名为 Unsigned, 下方用 Signed 命名至少 32 位的有符号整数类型.
    using Unsigned = std::uint_least16_t;
    using Signed = std::int_least32_t;
    static_assert(std::numeric_limits<Unsigned>::digits >= 16, "minimum value bits");
    static_assert(std::numeric_limits<Signed>::digits >= 31, "minimum signed value bits");
    static_assert(std::numeric_limits<long long>::digits >= 63, "long long minimum range");
    Unsigned value = 65535u;
    std::uintmax_t wide = value;
    Signed negative = -100000L;
    std::intmax_t signed_wide = negative;
    assert(wide == 65535u && signed_wide == -100000L);
}
