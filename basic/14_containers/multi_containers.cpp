/* demo-meta
{
  "id": "basic.14_containers.multi_containers",
  "learned": true,
  "title": "允许重复键的关联容器",
  "standard": "c++98",
  "section": "14_containers",
  "kind": "library",
  "tags": [
    "containers",
    "multi_containers"
  ],
  "prerequisites": [
    "basic.14_containers.set",
    "basic.14_containers.map",
    "basic.16_utilities.pair",
    "basic.15_algorithms.iterator_range"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/multimap.html"
  ],
  "knowledge_points": [
    "multiset 与 multimap 允许重复键",
    "count 统计",
    "equal_range 遍历同键区间"
  ]
}
*/

#include <cassert>
#include <set>
#include <map>
#include <utility>

int main() {
    // 定义键类型为 int 的 multiset 容器 numbers, 也称有序多重集合.
    // multi 容器保留重复键;
    std::multiset<int> numbers; // numbers 为 {}.
    numbers.insert(2); // numbers 为 {2}.
    numbers.insert(2); // numbers 为 {2, 2}.
    assert(numbers.count(2) == 2);
    // 定义 multimap 容器 groups, 键类型为 int, 映射值类型为 char.
    // 以下列出包含的键值对, 不表示相同键的元素顺序.
    std::multimap<int, char> groups; // groups 为空.
    groups.insert(std::make_pair(1, 'a')); // groups 包含 {(1, 'a')}.
    groups.insert(std::make_pair(1, 'b')); // groups 包含 {(1, 'a'), (1, 'b')}.
    assert(groups.count(1) == 2);
    // equal_range 给出同一键的完整半开区间.
    // 术语解释: 半开区间通常是左闭右开区间, 极少使用左开右闭区间
    std::pair<std::multimap<int, char>::iterator, std::multimap<int, char>::iterator> range = groups.equal_range(1);
    int count = 0;
    for (; range.first != range.second; ++range.first) {
        assert(range.first->first == 1);
        ++count;
    }
    assert(count == 2);
}
