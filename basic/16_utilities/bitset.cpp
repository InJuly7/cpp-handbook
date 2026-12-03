/* demo-meta
{
  "id": "basic.16_utilities.bitset",
  "title": "bitset 固定位数的位集合",
  "standard": "c++98",
  "section": "16_utilities",
  "kind": "library",
  "tags": [
    "utilities",
    "bitset"
  ],
  "prerequisites": [
    "basic.01_values.fundamental_types"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/bitset.html"
  ]
}
*/

#include <cassert>
#include <bitset>

int main() {
    std::bitset<8> bits(5ul);
    assert(bits.test(0) && bits.test(2));
    assert(bits.count() == 2);
    bits.set(1);
    assert(bits.to_ulong() == 7);
    bits.reset(0);
    assert(bits.to_ulong() == 6);
    bits.flip(2);
    assert(bits.to_ulong() == 2);
}
