/* demo-meta
{
  "id": "basic.15_algorithms.reverse_iterator",
  "title": "反向迭代器",
  "standard": "c++98",
  "section": "15_algorithms",
  "kind": "library",
  "tags": [
    "algorithms",
    "reverse_iterator"
  ],
  "prerequisites": [
    "basic.14_containers.vector"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/iterator/reverse_iterator.html"
  ]
}
*/

#include <cassert>
#include <vector>
#include <iterator>

int main() {
    int data[] = {1, 2, 3};
    std::vector<int> values(data, data + 3);
    std::vector<int>::reverse_iterator it = values.rbegin();
    assert(*it == 3);
    ++it;
    assert(*it == 2);
    assert(values.rend() - values.rbegin() == 3);
}
