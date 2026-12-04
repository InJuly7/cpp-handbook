/* demo-meta
{
  "id": "basic.15_algorithms.reverse_iterator",
  "learned": false,
  "title": "反向迭代器",
  "standard": "c++98",
  "section": "15_algorithms",
  "kind": "library",
  "tags": [
    "algorithms",
    "reverse_iterator"
  ],
  "prerequisites": [
    "basic.14_containers.vector",
    "basic.15_algorithms.iterator_range"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/iterator/reverse_iterator.html"
  ],
  "knowledge_points": [
    "rbegin 与 rend",
    "反向递增的访问次序",
    "随机访问迭代器距离"
  ]
}
*/

#include <cassert>
#include <vector>
#include <iterator>

int main() {
    int data[] = {1, 2, 3};
    std::vector<int> values(data, data + 3);
    // 定义 vector<int>::reverse_iterator 类型的反向迭代器 it, 用 values.rbegin() 初始化.
    // rbegin() 从最后一个元素开始, ++it 向前一个元素移动.
    std::vector<int>::reverse_iterator it = values.rbegin();
    assert(*it == 3);
    ++it;
    assert(*it == 2);
    assert(values.rend() - values.rbegin() == 3);
}
