/* demo-meta
{
  "id": "basic.15_algorithms.inserter",
  "learned": true,
  "title": "插入迭代器",
  "standard": "c++98",
  "section": "15_algorithms",
  "kind": "library",
  "tags": [
    "algorithms",
    "inserter"
  ],
  "prerequisites": [
    "basic.14_containers.vector",
    "basic.15_algorithms.iterator_range"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/iterator/back_inserter.html"
  ],
  "knowledge_points": [
    "back_inserter 输出迭代器",
    "copy 复制区间",
    "复制时自动扩展目标容器"
  ]
}
*/

#include <cassert>
#include <algorithm>
#include <iterator>
#include <vector>

int main() {
    int data[] = {2, 4, 6};
    std::vector<int> values;
    // 调用 std::copy, 源区间为 [data, data + 3), 输出位置为 back_inserter(values).
    // back_inserter 把输出赋值转换为 push_back, 复制过程中自动追加元素.
    // std::copy(data, data + 3, std::back_inserter(values));

    // 创建 vector<int> 容器的尾插迭代器
    std::back_insert_iterator<std::vector<int> > out = std::back_inserter(values);
    for (int* p = data; p != data + 3; p++) {
        *out = *p;  // values.push_back(*p)
    }
    assert(values.front() == 2);
    assert(values.size() == 3 && values[2] == 6);
}
