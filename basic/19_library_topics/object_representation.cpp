/* demo-meta
{
  "id": "basic.19_library_topics.object_representation",
  "learned": true,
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
    "经 void* 复制回同类型对象并恢复指针类型",
    "缓冲区大小由 sizeof 推导"
  ],
  "prerequisites": [
    "basic.01_values.sizeof_operator",
    "basic.06_pointers.void_pointer"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/string/byte/memcpy.html",
    "https://en.cppreference.com/w/cpp/language/static_cast.html"
  ]
}
*/

#include <cassert>
#include <cstring>

int main() {
    unsigned int original = 37;
    // 定义 unsigned char 数组 bytes, 元素个数由 sizeof(original) 指定.
    unsigned char bytes[sizeof(original)];
    // 将 original 的对象内存中数据复制到 bytes, 字节数等于整个数组的大小.
    std::memcpy(bytes, &original, sizeof(bytes));

    unsigned int restored = 0;
    void* destination = &restored;
    // destination 指向已经存在的 unsigned int 对象, memcpy 将字节复制到该对象中.
    std::memcpy(destination, bytes, sizeof(bytes));
    // 将 destination 转回 unsigned int*, 解引用读取恢复的值.
    assert(*static_cast<unsigned int*>(destination) == original);
}
