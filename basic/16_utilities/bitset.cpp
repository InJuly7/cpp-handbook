/* demo-meta
{
  "id": "basic.16_utilities.bitset",
  "learned": false,
  "title": "bitset 固定位数的位集合",
  "standard": "c++98",
  "section": "16_utilities",
  "kind": "library",
  "tags": [
    "utilities",
    "bitset"
  ],
  "prerequisites": [
    "basic.02_operators.bitwise"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/bitset.html"
  ],
  "knowledge_points": [
    "固定数量的位",
    "test 与 count",
    "set, reset 和 flip",
    "to_ulong"
  ]
}
*/

#include <cassert>
#include <bitset>

int main() {
    // 定义 bitset<8> 位集合对象 bits, 用 5ul 直接初始化它.
    // bitset<8> 保存 8 个位, 下标 0 对应最低位; 5 的第 0, 2 位为 1.
    std::bitset<8> bits(5ul);
    assert(bits.test(0) && bits.test(2));
    assert(bits.count() == 2);
    // set 置 1, reset 清零, flip 翻转指定的位.
    bits.set(1);
    assert(bits.to_ulong() == 7);
    bits.reset(0);
    assert(bits.to_ulong() == 6);
    bits.flip(2);
    assert(bits.to_ulong() == 2);
}
