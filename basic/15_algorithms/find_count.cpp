/* demo-meta
{
  "id": "basic.15_algorithms.find_count",
  "title": "查找与计数",
  "standard": "c++98",
  "section": "15_algorithms",
  "kind": "library",
  "tags": [
    "algorithms",
    "find_count"
  ],
  "prerequisites": [
    "basic.14_containers.vector"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/algorithm/find.html"
  ]
}
*/

#include <cassert>
#include <algorithm>

int main() {
    int values[] = {1, 3, 3, 5};
    int* found = std::find(values, values + 4, 3);
    assert(found == values + 1);
    assert(std::find(values, values + 4, 8) == values + 4);
    assert(std::count(values, values + 4, 3) == 2);
}
