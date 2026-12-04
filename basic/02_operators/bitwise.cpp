/* demo-meta
{
  "id": "basic.02_operators.bitwise",
  "learned": true,
  "title": "位运算与标志位",
  "standard": "c++98",
  "section": "02_operators",
  "kind": "language",
  "tags": [
    "operators",
    "bitwise"
  ],
  "prerequisites": [
    "basic.01_values.constants",
    "basic.02_operators.assignment_increment"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/operator_arithmetic.html"
  ],
  "knowledge_points": [
    "无符号左移与右移",
    "按位与, 或, 异或和取反",
    "标志位设置与清除"
  ]
}
*/

#include <cassert>

int main() {
    // 将无符号整数字面量 1u 左移 0 位, 用结果初始化 readable 位掩码.
    const unsigned int readable = 1u << 0;
    const unsigned int writable = 1u << 1;
    // 将 readable 与 writable 作按位或运算, 用结果初始化 flags.
    // | 合并标志, & 检查标志; 每个标志占一个不同的位.
    unsigned int flags = readable | writable;
    assert((flags & readable) != 0);
    // ~ 取反后再按位与, 只清除 writable 位.
    flags &= ~writable;
    assert(flags == readable);
    // ^ 翻转指定的位; 右移一位在此相当于除以 2.
    flags ^= readable;
    assert(flags == 0);
    assert((8u >> 1) == 4u);
}
