/* demo-meta
{
  "id": "basic.14_containers.queue",
  "learned": true,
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
    // 以下按队首到队尾列出元素.
    std::queue<int> values; // values 为 {}.
    values.push(1); // values 为 {1}.
    values.push(2); // values 为 {1, 2}.
    assert(values.front() == 1 && values.back() == 2);
    // queue 按先进先出顺序, pop 移除最早入队(队首)的元素.
    values.pop(); // values 为 {2}.
    assert(values.front() == 2 && values.size() == 1);
}
