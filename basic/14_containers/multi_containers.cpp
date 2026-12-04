/* demo-meta
{
  "id": "basic.14_containers.multi_containers",
  "learned": false,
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
    // multi 容器保留重复键; equal_range 给出同一键的完整半开区间.
    std::multiset<int> numbers;
    numbers.insert(2);
    numbers.insert(2);
    assert(numbers.count(2) == 2);
    // 定义 multimap 容器 groups, 键类型为 int, 映射值类型为 char.
    std::multimap<int, char> groups;
    groups.insert(std::make_pair(1, 'a'));
    groups.insert(std::make_pair(1, 'b'));
    assert(groups.count(1) == 2);
    std::pair<std::multimap<int, char>::iterator, std::multimap<int, char>::iterator> range = groups.equal_range(1);
    int count = 0;
    for (; range.first != range.second; ++range.first) {
        assert(range.first->first == 1);
        ++count;
    }
    assert(count == 2);
}
