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
    " 使用另一类型的对齐要求"
  ],
  "prerequisites": [
    "basic.07_classes.struct",
    "advanced.constant_evaluation.static_assert"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/alignas.html"
  ]
}
*/

#include <cassert>

// 请求至少满足 double 的对齐要求, 再用 alignof 核对标准保证的下界.
// 定义结构体 Buffer, 用 alignas(double) 指定对齐要求.
struct alignas(double) Buffer {
    char value;
};
int main() {
    // 用 alignof 分别查询 Buffer 和 double 的对齐要求, 比较两者.
    static_assert(alignof(Buffer) >= alignof(double), "required alignment");
    Buffer buffer = {'x'};
    assert(buffer.value == 'x');
}
