/* demo-meta
{
  "id": "basic.16_utilities.pair",
  "learned": false,
  "title": "pair 与字典序比较",
  "standard": "c++98",
  "section": "16_utilities",
  "kind": "library",
  "tags": [
    "utilities",
    "pair"
  ],
  "prerequisites": [
    "basic.07_classes.struct",
    "basic.02_operators.comparison"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/pair.html"
  ],
  "knowledge_points": [
    "pair 保存两个值",
    "make_pair 推导类型",
    "first 与 second",
    "字典序比较"
  ]
}
*/

#include <cassert>
#include <utility>

int main() {
    // 定义 pair<int, char> 对象 first, 用 make_pair(1, 'b') 初始化它.
    std::pair<int, char> first = std::make_pair(1, 'b');
    std::pair<int, char> second = std::make_pair(2, 'a');
    assert(first.first == 1 && first.second == 'b');
    // pair 按字典序比较: first 成员相同时, 才比较 second 成员.
    assert(first < second);
    second.first = 1;
    assert(second < first);
}
