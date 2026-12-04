/* demo-meta
{
  "id": "basic.05_arrays.array",
  "learned": true,
  "title": "数组初始化与遍历",
  "standard": "c++98",
  "section": "05_arrays",
  "kind": "language",
  "tags": [
    "arrays",
    "array"
  ],
  "prerequisites": [
    "basic.01_values.constants",
    "basic.03_control_flow.for_loop"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/array.html"
  ],
  "knowledge_points": [
    "定长数组",
    "部分初始化后的补零",
    "sizeof 计算元素个数",
    "下标遍历"
  ]
}
*/

#include <cassert>
#include <cstddef>

int main() {
    // 定义含 4 个 int 元素的数组 values, 用 {2, 4} 对它进行聚合初始化.
    // 只给出前两个初值, 剩余元素自动补零; 下标从 0 开始.
    int values[4] = {2, 4};
    assert(values[2] == 0 && values[3] == 0);
    // 数组总字节数除以单个元素字节数, 得到元素个数.
    const std::size_t count = sizeof(values) / sizeof(values[0]);
    int sum = 0;
    for (std::size_t i = 0; i < count; ++i) {
        sum += values[i];
    }
    assert(count == 4 && sum == 6);
}
