/* demo-meta
{
  "id": "advanced.library.nonmember_const_iterators",
  "learned": false,
  "title": "标准非成员只读迭代器接口",
  "standard": "c++14",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "nonmember_const_iterators"
  ],
  "knowledge_points": [
    "std::cbegin 和 std::cend 适配容器与数组",
    "std::crbegin 和 std::crend 反向遍历",
    "统一执行只读算法"
  ],
  "prerequisites": [
    "advanced.library.const_iterator_positions"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/iterator/begin.html"
  ]
}
*/

#include <cassert>
#include <algorithm>
#include <iterator>
#include <type_traits>
#include <vector>

int main() {
    int array[] = {2, 4, 6};
    std::vector<int> values{2, 4, 6};
    // 非成员 cbegin/cend 同时适配数组和容器, 统一提供只读迭代器.
    auto first = std::cbegin(array);
    static_assert(std::is_same<decltype(first), const int*>::value, "const array access");
    bool same = std::equal(std::cbegin(array), std::cend(array), std::cbegin(values));
    auto last = std::crbegin(values);
    assert(same && *last == 6);
    assert(std::distance(std::crbegin(values), std::crend(values)) == 3);
}
