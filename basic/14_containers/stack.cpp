/* demo-meta
{
  "id": "basic.14_containers.stack",
  "learned": true,
  "title": "stack 后进先出",
  "standard": "c++98",
  "section": "14_containers",
  "kind": "library",
  "tags": [
    "containers",
    "stack"
  ],
  "prerequisites": [
    "basic.14_containers.vector"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/stack.html"
  ],
  "knowledge_points": [
    "后进先出",
    "push 与 pop",
    "top 访问栈顶",
    "empty 与 size"
  ]
}
*/

#include <cassert>
#include <stack>

int main() {
    // 定义元素类型为 int 的 stack 栈适配器 values.
    // 以下按栈底到栈顶列出元素.
    std::stack<int> values; // values 为 {}.
    values.push(1); // values 为 {1}.
    values.push(2); // values 为 {1, 2}, 栈顶为 2.
    // stack 后进先出, top() 访问最后压入的元素, 即栈顶元素, pop() 将它移除.
    assert(values.top() == 2);
    values.pop(); // values 为 {1}, 栈顶为 1.
    assert(values.top() == 1 && values.size() == 1);
    values.pop(); // values 为 {}.
    assert(values.empty());
}
