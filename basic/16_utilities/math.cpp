/* demo-meta
{
  "id": "basic.16_utilities.math",
  "learned": true,
  "title": "cmath 与浮点误差容限",
  "standard": "c++98",
  "section": "16_utilities",
  "kind": "library",
  "tags": [
    "utilities",
    "math"
  ],
  "prerequisites": [
    "basic.02_operators.arithmetic",
    "basic.02_operators.comparison"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/numeric/math.html"
  ],
  "knowledge_points": [
    "sqrt 平方根",
    "fabs 绝对值",
    "误差容限比较",
    "floor 与 ceil",
    "pow 幂运算, log10 常用对数, cos 余弦"
  ]
}
*/

#include <cassert>
#include <cmath>

int main() {
    // 调用 std::sqrt, 传入 2.0 求平方根, 用返回值初始化 double 变量 root.
    double root = std::sqrt(2.0);
    // 浮点计算可能有舍入误差, 用差值的绝对值与容限比较.
    assert(std::fabs(root * root - 2.0) < 1e-12);
    // floor 向负无穷方向取整, ceil 向正无穷方向取整.
    assert(std::floor(2.75) == 2.0);
    assert(std::ceil(2.25) == 3.0);
    assert(std::fabs(-3.0) == 3.0);

    assert(std::fabs(std::pow(2.0, 3.0) - 8.0) < 1e-12);
    assert(std::fabs(std::log10(100.0) - 2.0) < 1e-12);
    assert(std::fabs(std::cos(0.0) - 1.0) < 1e-12); // 三角函数的角度单位是弧度.
}
