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
    // 0b 表示二进制. 从右往左数, readable 的第 0 位为 1, writable 的第 1 位为 1.
    constexpr unsigned readable = 0b0001u;
    constexpr unsigned writable = 0b0010u;
    // flags 的低两位都是 1, 同时包含 readable 和 writable 两个标志.
    constexpr unsigned flags = 0b0011u;

    static_assert(readable == (1u << 0), "first bit");
    static_assert(writable == (1u << 1), "second bit");
    assert((flags & readable) != 0 && (flags & writable) != 0);
}
