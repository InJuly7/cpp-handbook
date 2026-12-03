/* demo-meta
{
  "id": "basic.02_operators.bitwise",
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
    const unsigned int readable = 1u << 0;
    const unsigned int writable = 1u << 1;
    unsigned int flags = readable | writable;
    assert((flags & readable) != 0);
    flags &= ~writable;
    assert(flags == readable);
    flags ^= readable;
    assert(flags == 0);
    assert((8u >> 1) == 4u);
}
