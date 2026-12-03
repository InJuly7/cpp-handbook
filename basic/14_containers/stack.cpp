/* demo-meta
{
  "id": "basic.14_containers.stack",
  "title": "stack 后进先出",
  "standard": "c++98",
  "section": "14_containers",
  "kind": "library",
  "tags": [
    "containers",
    "stack"
  ],
  "prerequisites": [
    "basic.10_templates.class_template"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/stack.html"
  ]
}
*/

#include <cassert>
#include <stack>

int main() {
    std::stack<int> values;
    values.push(1);
    values.push(2);
    assert(values.top() == 2);
    values.pop();
    assert(values.top() == 1 && values.size() == 1);
    values.pop();
    assert(values.empty());
}
