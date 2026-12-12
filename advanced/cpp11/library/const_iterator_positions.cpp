/* demo-meta
{
  "id": "advanced.library.const_iterator_positions",
  "learned": true,
  "title": "使用 const_iterator 指定插入位置",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "const_iterator_positions"
  ],
  "knowledge_points": [
    "cbegin 和 cend 获取只读迭代器",
    "find 只读查找",
    "insert 接受 const_iterator 位置",
    "用返回的 iterator 继续访问"
  ],
  "prerequisites": [
    "basic.15_algorithms.find_count",
    "basic.14_containers.vector",
    "advanced.type_system.auto_deduction",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/vector/insert.html"
  ]
}
*/

#include <cassert>
#include <algorithm>
#include <type_traits>
#include <vector>

int main() {
    std::vector<int> values{2, 6, 8};
    // 用 values.cbegin() 和 values.cend() 给出只读迭代器区间, 搜索 6 得到 position.
    auto position = std::find(values.cbegin(), values.cend(), 6);
    static_assert(std::is_same<decltype(position), std::vector<int>::const_iterator>::value, "read only position");
    // 不能通过 *position 修改 6, 但 values 本身可修改.
    // 用 position 指定位置, 在 6 前面插入 4, values 变成 {2, 4, 6, 8}.
    auto inserted = values.insert(position, 4);
    // 原来的 position 已失效. insert 返回指向新元素 4 的 iterator, 用它初始化 inserted.
    assert(*inserted == 4 && values.size() == 4 && values[2] == 6);

    // 找不到 99, 所以 absent 等于 values.cend(). 在这个位置插入 10 就是追加到末尾.
    auto absent = std::find(values.cbegin(), values.cend(), 99);
    // values 变成 {2, 4, 6, 8, 10}
    auto appended = values.insert(absent, 10);
    assert(*appended == 10 && values.back() == 10 && values.size() == 5);
}
