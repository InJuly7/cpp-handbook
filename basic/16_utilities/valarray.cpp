/* demo-meta
{
  "id": "basic.16_utilities.valarray",
  "learned": true,
  "title": "valarray 逐元素运算",
  "standard": "c++98",
  "section": "16_utilities",
  "kind": "library",
  "tags": [
    "utilities",
    "valarray"
  ],
  "prerequisites": [
    "basic.05_arrays.array",
    "basic.02_operators.arithmetic"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/numeric/valarray.html"
  ],
  "knowledge_points": [
    "由数组构造 valarray",
    "逐元素乘法",
    "sum 求和"
  ]
}
*/

#include <cassert>
#include <valarray>

int main() {
    int data[] = {1, 2, 3, 4, 5};
    // 定义 valarray<int> 数值数组 values, 用 data 指向的前 3 个元素初始化它.
    std::valarray<int> values(data, 3);
    assert(values.size() == 3);
    // valarray 的标量乘法作用于每个元素, sum() 再汇总所有元素.
    std::valarray<int> doubled = values * 2;
    assert(doubled[0] == 2 && doubled[2] == 6);
    assert(doubled.sum() == 12);
}
