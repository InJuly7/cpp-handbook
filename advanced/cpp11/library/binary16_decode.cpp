/* demo-meta
{
  "id": "advanced.library.binary16_decode",
  "learned": true,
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
    // 按 binary16 格式拆分低 16 位. 从高到低依次为 1 位符号, 5 位指数, 10 位小数.
    // 0x3e00 拆成 0 | 01111 | 1000000000, 即 negative 为 false, exponent 为 15, fraction 为 512.
    const unsigned int exponent = static_cast<unsigned int>((code >> 10) & 0x1fu);
    const unsigned int fraction = static_cast<unsigned int>(code & 0x3ffu);
    const bool negative = (code & 0x8000u) != 0;
    if (exponent == 31) {
        // 指数位全为 1 时, 小数为 0 表示无穷, 非 0 表示 NaN.
        // 用 kind 区分这两类, 返回值中的 0.0 只占位. 仅 zero 和 finite 使用数值字段.
        return {fraction == 0 ? Kind::infinity : Kind::nan, negative, 0.0};
    }
    // 正规数在 10 位小数前补上隐含的 1, 相当于加 1024. exponent 为 0 时不补.
    const unsigned int significand = exponent == 0 ? fraction : 1024u + fraction;
    // 正规数的实际指数是 exponent - 15. 用整数表示有效数时放大了 1024 倍, 所以指数再减 10.
    // 次正规数的实际指数固定为 1 - 15 = -14, 再减 10 得到 -24.
    const int power = exponent == 0 ? -24 : static_cast<int>(exponent) - 25;
    // std::ldexp 计算 significand 乘以 2 的 power 次幂.
    // 对 0x3e00, significand = 1024 + 512 = 1536, power = 15 - 25 = -10, 结果为 1536 / 1024 = 1.5.
    const double magnitude = std::ldexp(static_cast<double>(significand), power);
    // 指数和小数都为 0 时, 用 negative 区分正零和负零.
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
    // 正的次正规数从 0x0001 到 0x03ff. 从 0x0400 开始进入正规数范围.
    Decoded smallest = decode(0x0001u);
    Decoded largest_small = decode(0x03ffu);
    assert(smallest.kind == Kind::finite && smallest.value == std::ldexp(1.0, -24));
    assert(largest_small.value == std::ldexp(1023.0, -24));
    Decoded minimum_normal = decode(0x0400u);
    assert(minimum_normal.kind == Kind::finite && minimum_normal.value == std::ldexp(1.0, -14));
    Decoded fraction = decode(0x3e00u);
    assert(fraction.kind == Kind::finite && close_to(fraction.value, 1.5));
    Decoded largest = decode(0x7bffu);
    // 此时 exponent 为 30, fraction 为 1023, 最大有限值为 (1024 + 1023) * 32 = 65504.
    assert(largest.kind == Kind::finite && close_to(largest.value, 65504.0));
    Decoded infinity = decode(0x7c00u);
    Decoded negative_infinity = decode(0xfc00u);
    assert(infinity.kind == Kind::infinity && !infinity.negative);
    assert(negative_infinity.kind == Kind::infinity && negative_infinity.negative);
    Decoded quiet = decode(0x7e00u);
    Decoded signaling = decode(0x7c01u);
    assert(quiet.kind == Kind::nan && signaling.kind == Kind::nan);
}
