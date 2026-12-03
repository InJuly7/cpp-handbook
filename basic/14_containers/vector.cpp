/* demo-meta
{
  "id": "basic.14_containers.vector",
  "title": "vector 动态数组",
  "standard": "c++98",
  "section": "14_containers",
  "kind": "library",
  "tags": [
    "containers",
    "vector"
  ],
  "prerequisites": [
    "basic.10_templates.class_template"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/vector.html"
  ]
}
*/

#include <cassert>
#include <vector>

int main() {
    std::vector<int> values;
    values.push_back(2);
    values.push_back(4);
    values.push_back(6);
    assert(values.size() == 3 && values[1] == 4);
    values.pop_back();
    assert(values.back() == 4);
    values.insert(values.begin(), 1);
    assert(values.front() == 1 && values.size() == 3);
    values.erase(values.begin());
    assert(values.front() == 2);
}
