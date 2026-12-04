/* demo-meta
{
  "id": "basic.15_algorithms.erase_remove",
  "learned": false,
  "title": "erase remove 删除元素",
  "standard": "c++98",
  "section": "15_algorithms",
  "kind": "idiom",
  "tags": [
    "algorithms",
    "erase_remove"
  ],
  "prerequisites": [
    "basic.14_containers.vector",
    "basic.15_algorithms.iterator_range"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/algorithm/remove.html"
  ],
  "knowledge_points": [
    "remove 压缩保留元素",
    "逻辑尾部与物理大小",
    "erase 真正删除尾部"
  ]
}
*/

#include <cassert>
#include <algorithm>
#include <vector>

int main() {
    int data[] = {1, 2, 2, 3};
    std::vector<int> values(data, data + 4);
    // 调用 std::remove, 移除指定区间中的值 2, 用返回的迭代器初始化 logical_end.
    // remove 将保留元素移到前部并返回逻辑尾部, 容器大小保持原值.
    std::vector<int>::iterator logical_end = std::remove(values.begin(), values.end(), 2);
    assert(values.size() == 4);
    assert(logical_end - values.begin() == 2);
    // erase 再删除逻辑尾部之后的区间, 真正缩小容器.
    values.erase(logical_end, values.end());
    assert(values.size() == 2 && values[0] == 1 && values[1] == 3);
}
