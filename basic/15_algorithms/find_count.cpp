/* demo-meta
{
  "id": "basic.15_algorithms.find_count",
  "learned": true,
  "title": "查找与计数",
  "standard": "c++98",
  "section": "15_algorithms",
  "kind": "library",
  "tags": [
    "algorithms",
    "find_count"
  ],
  "prerequisites": [
    "basic.05_arrays.array",
    "basic.06_pointers.pointer_arithmetic"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/algorithm/find.html"
  ],
  "knowledge_points": [
    "find 返回首个匹配位置",
    "未找到时返回尾后位置",
    "count 统计匹配个数"
  ]
}
*/

#include <cassert>
#include <algorithm>

int main() {
    int values[] = {1, 3, 3, 5};
    // 调用 std::find, 在半开区间 [values, values + 4) 中查找值 3, 用返回值初始化 found.
    // find 返回首个匹配位置,
    int* found = std::find(values, values + 4, 3);
    assert(found == values + 1);
    // 未找到匹配时返回传入的区间结束位置.
    assert(std::find(values, values + 4, 8) == values + 4);
    assert(std::count(values, values + 4, 3) == 2);
}
