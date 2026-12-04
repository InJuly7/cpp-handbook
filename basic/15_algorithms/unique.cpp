/* demo-meta
{
  "id": "basic.15_algorithms.unique",
  "learned": false,
  "title": "unique 压缩相邻重复值",
  "standard": "c++98",
  "section": "15_algorithms",
  "kind": "library",
  "tags": [
    "algorithms",
    "unique"
  ],
  "prerequisites": [
    "basic.05_arrays.array",
    "basic.06_pointers.pointer_arithmetic"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/algorithm/unique.html"
  ],
  "knowledge_points": [
    "只压缩相邻重复元素",
    "返回新的逻辑尾部",
    "检查保留区间"
  ]
}
*/

#include <cassert>
#include <algorithm>

int main() {
    int values[] = {1, 1, 2, 2, 3};
    // 调用 std::unique, 传入区间的起点和尾后指针, 用返回值初始化 end.
    // unique 压缩相邻重复项, 返回保留区间的尾后位置; 这里只检查该区间.
    int* end = std::unique(values, values + 5);
    assert(end - values == 3);
    assert(values[0] == 1 && values[1] == 2 && values[2] == 3);
}
