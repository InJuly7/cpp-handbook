/* demo-meta
{
  "id": "advanced.type_system.initializer_list",
  "learned": false,
  "title": "initializer_list 列表参数",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "initializer_list"
  ],
  "knowledge_points": [
    "接收花括号元素序列",
    " 遍历只读元素",
    " 空列表的累计结果"
  ],
  "prerequisites": [
    "advanced.type_system.list_initialization",
    "advanced.type_system.range_for"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/initializer_list.html"
  ]
}
*/

#include <cassert>
#include <initializer_list>

// initializer_list 接收花括号元素序列, 其中的元素以 const 方式访问.
int sum(std::initializer_list<int> values) {
    int result = 0;
    for (int value : values) {
        result += value;
    }
    return result;
}
int main() {
    assert(sum({1, 2, 3}) == 6);
    assert(sum({}) == 0);
}
