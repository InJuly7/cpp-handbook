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
    // 调用 std::cbegin(array), 得到指向首元素的 const int*.
    auto first = std::cbegin(array);
    static_assert(std::is_same<decltype(first), const int*>::value, "const array access");

    // std::cbegin 和 std::cend 也适用于容器. 从 values 的开头逐个比较 array 中的 3 个元素.
    bool same = std::equal(std::cbegin(array), std::cend(array), std::cbegin(values));

    // 只读反向区间从 crbegin 开始, 到 crend 结束. 解引用起点 last 得到末元素 6.
    auto last = std::crbegin(values);
    assert(same && *last == 6);
    assert(std::distance(std::crbegin(values), std::crend(values)) == 3);
}
