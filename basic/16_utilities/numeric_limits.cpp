/* demo-meta
{
  "id": "basic.16_utilities.numeric_limits",
  "learned": true,
  "title": "查询数值类型范围",
  "standard": "c++98",
  "section": "16_utilities",
  "kind": "library",
  "tags": [
    "utilities",
    "numeric_limits"
  ],
  "prerequisites": [
    "basic.01_values.fundamental_types"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/types/numeric_limits.html"
  ],
  "knowledge_points": [
    "数值类型特征",
    "整数范围",
    "浮点最小正规正数",
    "epsilon"
  ]
}
*/

#include <cassert>
#include <limits>

int main() {
    // 用 numeric_limits<int>::is_integer 查询 int 的整数类型特征.
    // 对 double 作同一查询时结果为 false.
    assert(std::numeric_limits<int>::is_integer);
    assert(std::numeric_limits<unsigned int>::min() == 0);
    assert(std::numeric_limits<int>::max() >= 32767);  // 查询 int 的最大值, 不假定具体位数.
    assert(std::numeric_limits<double>::min() > 0.0);  // 浮点 min() 是最小正规正数.
    // std::numeric_limits<double>::lowest() 最小负数 [C++11]
    // epsilon 是 1 与下一个可表示浮点数的差值.
    assert(std::numeric_limits<double>::epsilon() > 0.0);
}
