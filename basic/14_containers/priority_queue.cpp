/* demo-meta
{
  "id": "basic.14_containers.priority_queue",
  "title": "priority_queue 优先取最大值",
  "standard": "c++98",
  "section": "14_containers",
  "kind": "library",
  "tags": [
    "containers",
    "priority_queue"
  ],
  "prerequisites": [
    "basic.10_templates.class_template"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/priority_queue.html"
  ]
}
*/

#include <cassert>
#include <queue>

int main() {
    std::priority_queue<int> values;
    values.push(2);
    values.push(7);
    values.push(3);
    assert(values.top() == 7);
    values.pop();
    assert(values.top() == 3);
}
