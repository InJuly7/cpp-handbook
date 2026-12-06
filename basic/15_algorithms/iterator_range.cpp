/* demo-meta
{
  "id": "basic.15_algorithms.iterator_range",
  "learned": true,
  "title": "迭代器半开区间",
  "standard": "c++98",
  "section": "15_algorithms",
  "kind": "library",
  "tags": [
    "algorithms",
    "iterator_range"
  ],
  "prerequisites": [
    "basic.14_containers.list",
    "basic.03_control_flow.for_loop"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/iterator.html"
  ],
  "knowledge_points": [
    "begin 与 end 半开区间",
    "const_iterator 遍历",
    "advance 移动",
    "distance 计算距离"
  ]
}
*/

#include <cassert>
#include <list>
#include <iterator>

int main() {
    std::list<int> values (3, 2);  // {2, 2, 2}
    int sum = 0;
    // 用 list<int>::const_iterator 声明循环迭代器 it, 从 values.begin() 遍历到尾后位置.
    // 迭代器遍历半开区间 [begin(), end()), const_iterator 用于只读访问.
    for (std::list<int>::const_iterator it = values.begin(); it != values.end(); ++it) {
        sum += *it;
    }
    assert(sum == 6);
    std::list<int>::iterator it = values.begin();
    // advance 移动迭代器, distance 计算区间跨过的元素个数.
    std::advance(it, 2);
    assert(*it == 2 && std::distance(values.begin(), it) == 2);
    std::advance(it, 1); // 也可以 ++it;
    assert(it == values.end());

}
