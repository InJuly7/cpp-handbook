/* demo-meta
{
  "id": "advanced.constant_evaluation.constexpr_array_generation",
  "learned": false,
  "title": "编译期生成 array 内容",
  "standard": "c++17",
  "section": "constant_evaluation",
  "kind": "language",
  "tags": [
    "constant_evaluation",
    "constexpr_array_generation"
  ],
  "knowledge_points": [
    "常量求值中构造局部 array",
    "C++17 的可变下标访问参与 constexpr",
    "循环生成元素",
    "用静态断言检查表内容"
  ],
  "prerequisites": [
    "advanced.library.std_array",
    "advanced.constant_evaluation.relaxed_constexpr"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/array/operator_at.html"
  ]
}
*/

#include <cassert>
#include <array>
#include <cstddef>

constexpr std::array<int, 4> triangular_values() {
    std::array<int, 4> values{};
    int sum = 0;
    for (std::size_t i = 0; i < values.size(); ++i) {
        sum += static_cast<int>(i) + 1;
        // C++17 起 array 的非 const 下标访问可参与 constexpr, 因而能在常量求值中填表.
        values[i] = sum;
    }
    return values;
}
int main() {
    constexpr auto values = triangular_values();
    static_assert(values[0] == 1 && values[3] == 10, "generated table");
    assert(values[1] == 3 && values[2] == 6);
}
