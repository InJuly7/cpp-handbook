/* demo-meta
{
  "id": "basic.15_algorithms.iterator_range",
  "title": "迭代器半开区间",
  "standard": "c++98",
  "section": "15_algorithms",
  "kind": "library",
  "tags": [
    "algorithms",
    "iterator_range"
  ],
  "prerequisites": [
    "basic.14_containers.vector"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/iterator.html"
  ]
}
*/

#include <cassert>
#include <list>
#include <iterator>

int main() {
    std::list<int> values(3, 2);
    int sum = 0;
    for (std::list<int>::const_iterator it = values.begin();
         it != values.end(); ++it) {
        sum += *it;
    }
    assert(sum == 6);
    std::list<int>::iterator it = values.begin();
    std::advance(it, 2);
    assert(*it == 2 && std::distance(values.begin(), it) == 2);
}
