/* demo-meta
{
  "id": "basic.15_algorithms.unique",
  "title": "unique 压缩相邻重复值",
  "standard": "c++98",
  "section": "15_algorithms",
  "kind": "library",
  "tags": [
    "algorithms",
    "unique"
  ],
  "prerequisites": [
    "basic.14_containers.vector"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/algorithm/unique.html"
  ]
}
*/

#include <cassert>
#include <algorithm>

int main() {
    int values[] = {1, 1, 2, 2, 3};
    int* end = std::unique(values, values + 5);
    assert(end - values == 3);
    assert(values[0] == 1 && values[1] == 2 && values[2] == 3);
}
