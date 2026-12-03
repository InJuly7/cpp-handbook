/* demo-meta
{
  "id": "basic.15_algorithms.inserter",
  "title": "插入迭代器",
  "standard": "c++98",
  "section": "15_algorithms",
  "kind": "library",
  "tags": [
    "algorithms",
    "inserter"
  ],
  "prerequisites": [
    "basic.14_containers.vector"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/iterator/back_inserter.html"
  ]
}
*/

#include <cassert>
#include <algorithm>
#include <iterator>
#include <vector>

int main() {
    int data[] = {2, 4, 6};
    std::vector<int> values;
    std::copy(data, data + 3, std::back_inserter(values));
    assert(values.size() == 3 && values[2] == 6);
}
