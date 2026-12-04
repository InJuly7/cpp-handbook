/* demo-meta
{
  "id": "basic.14_containers.deque",
  "learned": false,
  "title": "deque 双端插入",
  "standard": "c++98",
  "section": "14_containers",
  "kind": "library",
  "tags": [
    "containers",
    "deque"
  ],
  "prerequisites": [
    "basic.14_containers.vector"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/deque.html"
  ],
  "knowledge_points": [
    "push_front 与 push_back",
    "两端访问",
    "pop_front",
    "下标随机访问"
  ]
}
*/

#include <cassert>
#include <deque>

int main() {
    // 定义元素类型为 int 的 deque 双端队列 values.
    std::deque<int> values;
    values.push_back(2);
    // deque 支持两端插入和删除, 同时支持用下标随机访问.
    values.push_front(1);
    values.push_back(3);
    assert(values.front() == 1 && values.back() == 3);
    values.pop_front();
    assert(values[0] == 2 && values.size() == 2);
}
