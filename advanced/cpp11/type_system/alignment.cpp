/* demo-meta
{
  "id": "advanced.type_system.alignment",
  "learned": false,
  "title": "alignas 与 alignof",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "alignment"
  ],
  "knowledge_points": [
    "alignas 指定对齐要求",
    " alignof 查询对齐要求",
    " 使用另一类型的对齐要求",
    "sizeof 查询包含填充的对象大小"
  ],
  "prerequisites": [
    "basic.01_values.sizeof_operator",
    "basic.07_classes.struct",
    "advanced.constant_evaluation.static_assert"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/alignas.html",
    "https://en.cppreference.com/w/cpp/language/sizeof.html"
  ]
}
*/

#include <cassert>
#include <cstddef>

// 请求至少满足 double 的对齐要求, 再用 alignof 核对标准保证的下界.
// 定义结构体 Buffer, 用 alignas(double) 指定对齐要求, 本机实测为 8 字节对齐.
struct alignas(double) Buffer {
    char value;
};
int main() {
    // 用 alignof 分别查询 Buffer 和 double 的对齐要求, 比较两者.
    static_assert(alignof(Buffer) >= alignof(double), "required alignment");
    // 用 sizeof(Buffer) 查询 Buffer 对象的字节数, 包括对齐所需的填充.
    const std::size_t buffer_size = sizeof(Buffer);
    static_assert(buffer_size % alignof(Buffer) == 0, "size is a multiple of alignment");
    Buffer buffer = {'x'};
    assert(buffer.value == 'x');
}
