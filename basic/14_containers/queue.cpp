/* demo-meta
{
  "id": "basic.14_containers.queue",
  "learned": false,
  "title": "queue 先进先出",
  "standard": "c++98",
  "section": "14_containers",
  "kind": "library",
  "tags": [
    "containers",
    "queue"
  ],
  "prerequisites": [
    "basic.14_containers.deque"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/queue.html"
  ],
  "knowledge_points": [
    "先进先出",
    "push 与 pop",
    "front 与 back",
    "size"
  ]
}
*/

#include <cassert>
#include <queue>

int main() {
    // 定义元素类型为 int 的 queue 队列适配器 values.
    std::queue<int> values;
    values.push(1);
    values.push(2);
    assert(values.front() == 1 && values.back() == 2);
    // queue 按先进先出顺序, pop 移除最早入队的元素.
    values.pop();
    assert(values.front() == 2 && values.size() == 1);
}
