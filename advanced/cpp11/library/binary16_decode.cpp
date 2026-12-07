/* demo-meta
{
  "id": "advanced.library.binary16_decode",
  "learned": false,
  "title": "二进制浮点编码的数学解码",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "binary16_decode"
  ],
  "knowledge_points": [
    "拆分外部格式的符号位与字段",
    "用 ldexp 计算有限值",
    "解码正规数与次正规数",
    "显式分类零与无穷及 NaN",
    "通过字段记录符号"
  ],
  "prerequisites": [
    "basic.02_operators.binary_fields",
    "advanced.type_system.scoped_enums",
    "advanced.library.integer_types"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/numeric/math/ldexp"
  ]
}
*/

#include <cassert>
#include <cstdint>
#include <cmath>
#include <limits>

enum class Kind { zero, finite, infinity, nan };
struct Decoded {
    Kind kind;
    bool negative;
    double value;
};
Decoded decode(std::uint_least16_t code) {
    // 输入是 1 个符号位, 5 个指数位和 10 个小数位的外部格式.
    const unsigned int exponent = static_cast<unsigned int>((code >> 10) & 0x1fu);
    const unsigned int fraction = static_cast<unsigned int>(code & 0x3ffu);
    const bool negative = (code & 0x8000u) != 0;
    if (exponent == 31) {
        // 特殊值通过 kind 表示, value 仅在 zero 和 finite 状态下使用.
        return {fraction == 0 ? Kind::infinity : Kind::nan, negative, 0.0};
    }
    // 正规数补上隐含的高位 1, 次正规数直接使用 fraction.
    const unsigned int significand = exponent == 0 ? fraction : 1024u + fraction;
    // 小数域已按整数保存, 指数再减去 10 位缩放量; ldexp 计算 significand * 2^power.
    const int power = exponent == 0 ? -24 : static_cast<int>(exponent) - 25;
    // 调用 std::ldexp, 将 significand 转成 double 并按 2 的 power 次幂缩放, 得到 magnitude.
    const double magnitude = std::ldexp(static_cast<double>(significand), power);
    const Kind kind = exponent == 0 && fraction == 0 ? Kind::zero : Kind::finite;
    return {kind, negative, negative ? -magnitude : magnitude};
}
bool close_to(double actual, double expected) {
    return std::fabs(actual - expected) <= std::fabs(expected) * std::numeric_limits<double>::epsilon() * 8.0;
}
int main() {
    Decoded positive_zero = decode(0x0000u);
    Decoded negative_zero = decode(0x8000u);
    assert(positive_zero.kind == Kind::zero && !positive_zero.negative);
    assert(negative_zero.kind == Kind::zero && negative_zero.negative);
    Decoded one = decode(0x3c00u);
    Decoded negative_one = decode(0xbc00u);
    assert(one.kind == Kind::finite && one.value == 1.0);
    assert(negative_one.kind == Kind::finite && negative_one.value == -1.0);
    Decoded smallest = decode(0x0001u);
    Decoded largest_small = decode(0x03ffu);
    assert(smallest.kind == Kind::finite && smallest.value == std::ldexp(1.0, -24));
    assert(largest_small.value == std::ldexp(1023.0, -24));
    Decoded minimum_normal = decode(0x0400u);
    assert(minimum_normal.kind == Kind::finite && minimum_normal.value == std::ldexp(1.0, -14));
    Decoded fraction = decode(0x3e00u);
    assert(fraction.kind == Kind::finite && close_to(fraction.value, 1.5));
    Decoded largest = decode(0x7bffu);
    assert(largest.kind == Kind::finite && close_to(largest.value, 65504.0));
    Decoded infinity = decode(0x7c00u);
    Decoded negative_infinity = decode(0xfc00u);
    assert(infinity.kind == Kind::infinity && !infinity.negative);
    assert(negative_infinity.kind == Kind::infinity && negative_infinity.negative);
    Decoded quiet = decode(0x7e00u);
    Decoded signaling = decode(0x7c01u);
    assert(quiet.kind == Kind::nan && signaling.kind == Kind::nan);
}
