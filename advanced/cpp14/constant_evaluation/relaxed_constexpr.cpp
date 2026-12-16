/* demo-meta
{
  "id": "advanced.constant_evaluation.relaxed_constexpr",
  "learned": false,
  "title": "constexpr 函数中的循环",
  "standard": "c++14",
  "section": "constant_evaluation",
  "kind": "language",
  "tags": [
    "constant_evaluation",
    "relaxed_constexpr"
  ],
  "knowledge_points": [
    "局部变量参与编译期计算",
    " 循环更新状态",
    " 编译期与运行期复用函数"
  ],
  "prerequisites": [
    "advanced.constant_evaluation.constexpr_function",
    "basic.03_control_flow.for_loop"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/constexpr.html"
  ]
}
*/

#include <cassert>

// C++14 起, constexpr 函数 sum_to 可以在循环中更新局部变量 sum.
constexpr int sum_to(int count) {
    int sum = 0;
    for (int value = 1; value <= count; ++value) {
        sum += value;
    }
    return sum;
}

int main() {
    // static_assert 要求在编译期求出 sum_to(4), 循环依次加上 1, 2, 3, 4.
    static_assert(sum_to(4) == 10, "compile-time loop");

    // count 是普通变量, 同一个 sum_to 也能在运行时调用.
    int count = 5;
    assert(sum_to(count) == 15);
}
