/* demo-meta
{
  "id": "basic.14_containers.list",
  "title": "list 节点转移",
  "standard": "c++98",
  "section": "14_containers",
  "kind": "library",
  "tags": [
    "containers",
    "list"
  ],
  "prerequisites": [
    "basic.14_containers.vector",
    "basic.06_pointers.address_dereference"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/list.html"
  ],
  "knowledge_points": [
    "list 迭代器",
    "节点间移动",
    "splice 转移节点",
    "转移后的源容器"
  ]
}
*/

#include <cassert>
#include <list>

int main() {
    std::list<int> first;
    first.push_back(1);
    first.push_back(3);
    std::list<int> second(1, 2);
    std::list<int>::iterator position = first.begin();
    ++position;
    first.splice(position, second);
    assert(second.empty() && first.size() == 3);
    position = first.begin();
    ++position;
    assert(*position == 2);
}
