/* demo-meta
{
  "id": "basic.15_algorithms.unique",
  "learned": true,
  "title": "unique 压缩相邻重复值",
  "standard": "c++98",
  "section": "15_algorithms",
  "kind": "library",
  "tags": [
    "algorithms",
    "unique"
  ],
  "prerequisites": [
    "basic.05_arrays.array",
    "basic.06_pointers.pointer_arithmetic",
    "basic.14_containers.vector"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/algorithm/unique.html"
  ],
  "knowledge_points": [
    "只压缩相邻重复元素",
    "不相邻的重复元素仍然保留",
    "返回新的逻辑尾部",
    "检查保留区间"
  ]
}
*/

#include <cassert>
#include <algorithm>
#include <vector>

int main() {
    int data[] = {1, 1, 2, 2, 3};
    std::vector<int> values(data, data + 5);
    // 定义 vector<int>::iterator 类型的迭代器 logical_end, 接收 unique 返回的新区间结束位置.
    // unique 只压缩相邻重复项; 有效区间为 {1, 2, 3}, 容器大小仍为 5.
    std::vector<int>::iterator logical_end = std::unique(values.begin(), values.end());
    assert(logical_end - values.begin() == 3 && values.size() == 5);
    assert(values[0] == 1 && values[1] == 2 && values[2] == 3);
    // 此时 logical_end 指向仍存在的第四个元素, 不是 values.end(), 可以写入.
    *logical_end = 1;
    // 只检查前 4 个元素 {1, 2, 3, 1}, 不读取未指定的第五个元素值.
    assert(std::count(values.begin(), logical_end + 1, 1) != 1);
    // logical_end 已指向有效区间之后
    logical_end = std::unique(values.begin(), logical_end + 1);
    // 两个 1 不相邻, unique 不压缩它们; 有效区间仍为 {1, 2, 3, 1}.
    assert(values.size() == 5);
    assert(logical_end - values.begin() == 4);
    assert(values[0] == 1 && values[1] == 2 && values[2] == 3 && values[3] == 1);
    // 缩减 vector 空间
    values.erase(logical_end, values.end());
    assert(values.size() == 4);
}
