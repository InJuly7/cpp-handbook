/* demo-meta
{
  "id": "basic.15_algorithms.sort_search",
  "learned": true,
  "title": "排序与二分查找",
  "standard": "c++98",
  "section": "15_algorithms",
  "kind": "library",
  "tags": [
    "algorithms",
    "sort_search"
  ],
  "prerequisites": [
    "basic.05_arrays.array",
    "basic.06_pointers.pointer_arithmetic"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/algorithm/lower_bound.html"
  ],
  "knowledge_points": [
    "sort 升序排列",
    "binary_search",
    "lower_bound 与 upper_bound",
    "重复值区间"
  ]
}
*/

#include <cassert>
#include <algorithm>

int main() {
    int values[] = {5, 1, 3, 3};
    // 调用 std::sort, 对半开区间 [values, values + 4) 排序.
    std::sort(values, values + 4);
    assert(values[0] == 1 && values[3] == 5);
    assert(std::binary_search(values, values + 4, 3));
    // 有序区间中, lower_bound 找首个 >= 3 的位置, upper_bound 找首个 > 3 的位置.
    int* first = std::lower_bound(values, values + 4, 3);
    int* last = std::upper_bound(values, values + 4, 3);
    assert(last - first == 2);
    assert(first == &values[1]);
    assert(last == &values[3]);
}
