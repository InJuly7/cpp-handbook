/* demo-meta
{
  "id": "basic.15_algorithms.numeric_algorithms",
  "learned": true,
  "title": "累加与部分和",
  "standard": "c++98",
  "section": "15_algorithms",
  "kind": "library",
  "tags": [
    "algorithms",
    "numeric_algorithms"
  ],
  "prerequisites": [
    "basic.05_arrays.array",
    "basic.02_operators.arithmetic"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/algorithm/accumulate.html"
  ],
  "knowledge_points": [
    "accumulate 累加",
    "partial_sum 部分和",
    "inner_product 内积"
  ]
}
*/

#include <cassert>
#include <numeric>

int main() {
    int values[] = {1, 2, 3};
    // 调用 std::accumulate, 区间为 [values, values + 3), 初值为 0, 用返回值初始化 sum.
    // accumulate 从初值 0 开始累计;
    int sum = std::accumulate(values, values + 3, 0);
    assert(sum == 6);
    int partial[3] = {0, 0, 0};
    // partial_sum 依次保存每个前缀的和.
    std::partial_sum(values, values + 3, partial);
    assert(partial[0] == 1 && partial[1] == 3 && partial[2] == 6);
    // 逐项相乘再累计: 1*1 + 2*3 + 3*6 = 25.
    assert(std::inner_product(values, values + 3, partial, 0) == 25);
}
