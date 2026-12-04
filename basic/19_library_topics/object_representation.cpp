/* demo-meta
{
  "id": "basic.19_library_topics.object_representation",
  "learned": false,
  "title": "通过字符缓冲区复制对象表示",
  "standard": "c++98",
  "section": "19_library_topics",
  "kind": "library",
  "tags": [
    "library_topics",
    "object_representation"
  ],
  "knowledge_points": [
    "unsigned char 缓冲区容纳对象表示",
    "memcpy 复制字节",
    "按原类型恢复值",
    "缓冲区大小由 sizeof 推导"
  ],
  "prerequisites": [
    "basic.01_values.sizeof_operator",
    "basic.06_pointers.address_dereference"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/string/byte/memcpy.html"
  ]
}
*/

#include <cassert>
#include <cstring>

int main() {
    unsigned int original = 37;
    // 定义 unsigned char 数组 bytes, 元素个数由 sizeof(original) 指定.
    unsigned char bytes[sizeof(original)];
    // 用 unsigned char 缓冲区保存对象表示, 再按相同字节数复制回同类型对象.
    std::memcpy(bytes, &original, sizeof(original));
    unsigned int restored = 0;
    std::memcpy(&restored, bytes, sizeof(restored));
    assert(restored == original);
}
