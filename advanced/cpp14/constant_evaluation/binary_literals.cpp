/* demo-meta
{
  "id": "advanced.constant_evaluation.binary_literals",
  "learned": true,
  "title": "二进制字面量",
  "standard": "c++14",
  "section": "constant_evaluation",
  "kind": "language",
  "tags": [
    "constant_evaluation",
    "binary_literals"
  ],
  "knowledge_points": [
    "0b 前缀",
    " 二进制位掩码",
    " 字面量与移位表达式的对应"
  ],
  "prerequisites": [
    "basic.02_operators.bitwise"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/integer_literal.html"
  ]
}
*/

#include <cassert>

int main() {
    // 同一个整数 10 可以用四种进制表示.
    // 十进制写作 10, 不加前缀.
    // 八进制写作 012, 前缀是 0.
    // 十六进制写作 0xA, 前缀是 0x 或 0X.
    // 二进制写作 0b1010, 前缀是 0b 或 0B (C++14 起).

    // 后缀 u 表示无符号. 从右往左数, readable 的第 0 位为 1, writable 的第 1 位为 1.
    constexpr unsigned readable = 0b0001u;
    constexpr unsigned writable = 0b0010u;
    // flags 的低两位都是 1, 同时包含 readable 和 writable 两个标志.
    constexpr unsigned flags = 0b0011u;

    static_assert(readable == (1u << 0), "first bit");
    static_assert(writable == (1u << 1), "second bit");
    assert((flags & readable) != 0 && (flags & writable) != 0);
}
