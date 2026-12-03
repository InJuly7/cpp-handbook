/* demo-meta
{
  "id": "basic.14_containers.deque",
  "title": "deque 双端插入",
  "standard": "c++98",
  "section": "14_containers",
  "kind": "library",
  "tags": [
    "containers",
    "deque"
  ],
  "prerequisites": [
    "basic.10_templates.class_template"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/deque.html"
  ]
}
*/

#include <cassert>
#include <deque>

int main() {
    std::deque<int> values;
    values.push_back(2);
    values.push_front(1);
    values.push_back(3);
    assert(values.front() == 1 && values.back() == 3);
    values.pop_front();
    assert(values[0] == 2 && values.size() == 2);
}
