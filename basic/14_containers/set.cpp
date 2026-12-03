/* demo-meta
{
  "id": "basic.14_containers.set",
  "title": "set 去重与排序",
  "standard": "c++98",
  "section": "14_containers",
  "kind": "library",
  "tags": [
    "containers",
    "set"
  ],
  "prerequisites": [
    "basic.10_templates.class_template"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/set.html"
  ]
}
*/

#include <cassert>
#include <set>
#include <utility>

int main() {
    std::set<int> values;
    values.insert(3);
    values.insert(1);
    std::pair<std::set<int>::iterator, bool> result = values.insert(3);
    assert(!result.second && values.size() == 2);
    assert(*values.begin() == 1);
    assert(values.find(3) != values.end());
    std::set<int>::size_type erased = values.erase(3);
    assert(erased == 1 && values.count(3) == 0);
}
