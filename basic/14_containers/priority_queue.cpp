/* demo-meta
{
  "id": "basic.14_containers.priority_queue",
  "learned": false,
  "title": "priority_queue 优先取最大值",
  "standard": "c++98",
  "section": "14_containers",
  "kind": "library",
  "tags": [
    "containers",
    "priority_queue"
  ],
  "prerequisites": [
    "basic.14_containers.queue",
    "basic.02_operators.comparison"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/priority_queue.html"
  ],
  "knowledge_points": [
    "按优先级取出",
    "默认最大值优先",
    "top 查询",
    "pop 后更新最大值"
  ]
}
*/

#include <cassert>
#include <queue>

int main() {
    // 定义元素类型为 int 的 priority_queue 优先队列适配器 values.
    std::priority_queue<int> values;
    values.push(2);
    values.push(7);
    values.push(3);
    // 默认比较规则让最大值位于 top(), pop 后下一个最大值成为顶部.
    assert(values.top() == 7);
    values.pop();
    assert(values.top() == 3);
}
