/* demo-meta
{
  "id": "basic.15_algorithms.sort_search",
  "title": "排序与二分查找",
  "standard": "c++98",
  "section": "15_algorithms",
  "kind": "library",
  "tags": [
    "algorithms",
    "sort_search"
  ],
  "prerequisites": [
    "basic.14_containers.vector"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/algorithm/lower_bound.html"
  ]
}
*/

#include <cassert>
#include <algorithm>

int main() {
    int values[] = {5, 1, 3, 3};
    std::sort(values, values + 4);
    assert(values[0] == 1 && values[3] == 5);
    assert(std::binary_search(values, values + 4, 3));
    int* first = std::lower_bound(values, values + 4, 3);
    int* last = std::upper_bound(values, values + 4, 3);
    assert(last - first == 2);
}
