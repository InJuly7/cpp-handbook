/* demo-meta
{
  "id": "basic.14_containers.deque",
  "learned": true,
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
    // push_back: 尾插, push_front 头插
    // pop_back: 删除尾元素, pop_front 删除头元素
    std::deque<int> values; // values 为 {}.
    values.push_back(2); // values 为 {2}.
    // deque 支持两端插入和删除, 同时支持用下标随机访问.
    values.push_front(1); // values 为 {1, 2}.
    values.push_back(3); // values 为 {1, 2, 3}.
    assert(values.front() == 1 && values.back() == 3);
    values.pop_front(); // values 为 {2, 3}.
    assert(values[0] == 2 && values.size() == 2);
    values.pop_back(); // values 为 {2}.
    assert(values.size() == 1 && values.back() == 2);
    // vector/deque 的 operator[] 越界访问会产生未定义行为; at() 会检查边界.
    assert(values.at(0) == 2);
    /*
     * 错误用法, 不执行:
     * 下标超出 values 的有效范围, at() 会在运行期抛出 std::out_of_range.
     * 此代码可以编译, 没有标准要求的编译报错; 异常消息的具体文字由实现决定.
     * values.at(values.size() + 1);
     */
}
