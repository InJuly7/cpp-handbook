/* demo-meta
{
  "id": "basic.14_containers.queue",
  "title": "queue 先进先出",
  "standard": "c++98",
  "section": "14_containers",
  "kind": "library",
  "tags": [
    "containers",
    "queue"
  ],
  "prerequisites": [
    "basic.10_templates.class_template"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/queue.html"
  ]
}
*/

#include <cassert>
#include <queue>

int main() {
    std::queue<int> values;
    values.push(1);
    values.push(2);
    assert(values.front() == 1 && values.back() == 2);
    values.pop();
    assert(values.front() == 2 && values.size() == 1);
}
