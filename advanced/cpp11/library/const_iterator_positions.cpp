/* demo-meta
{
  "id": "advanced.library.const_iterator_positions",
  "learned": false,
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
    // 插入接口可用 const_iterator 表达位置, 只读的是迭代器访问权限而非整个容器.
    // 传入只读迭代器 position 指定插入位置, 用 insert 返回的迭代器初始化 inserted.
    auto inserted = values.insert(position, 4);
    assert(*inserted == 4 && values.size() == 4 && values[2] == 6);
    // insert 之后使用新返回的迭代器, 旧位置可能已失效.
    auto absent = std::find(values.cbegin(), values.cend(), 99);
    auto appended = values.insert(absent, 10);
    assert(*appended == 10 && values.back() == 10);
}
