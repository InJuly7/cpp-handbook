/* demo-meta
{
  "id": "advanced.constant_evaluation.constexpr_composition",
  "learned": true,
  "title": "组合 constexpr 对象与函数",
  "standard": "c++11",
  "section": "constant_evaluation",
  "kind": "language",
  "tags": [
    "constant_evaluation",
    "constexpr_composition"
  ],
  "knowledge_points": [
    "constexpr 构造函数创建字面值对象",
    "成员查询和非成员函数组合求值",
    "结果成为整数模板实参",
    "同一函数接受运行期对象"
  ],
  "prerequisites": [
    "advanced.constant_evaluation.constexpr_class",
    "advanced.constant_evaluation.const_and_constexpr",
    "advanced.type_system.auto_deduction"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/constexpr.html"
  ]
}
*/

#include <cassert>
#include <array>

class Interval {
    int first_, last_;

   public:
    constexpr Interval(int first, int last) : first_(first), last_(last) {}
    constexpr int first() const { return first_; }
    constexpr int last() const { return last_; }
    constexpr int width() const { return last_ - first_; }
};
constexpr Interval covering(const Interval& a, const Interval& b) {
    return Interval(a.first() < b.first() ? a.first() : b.first(), a.last() > b.last() ? a.last() : b.last());
}
int main() {
    constexpr Interval a(2, 5), b(4, 9);
    // 常量对象的成员查询与构造继续组合求值, 得到新的 constexpr 对象.
    // 用 covering(a, b) 的常量结果初始化 combined, 由 auto 推导出 Interval.
    constexpr auto combined = covering(a, b);
    static_assert(combined.width() == 7, "composed constant");
    static_assert(combined.first() == 2, "composed constant");
    static_assert(combined.last() == 9, "composed constant");
    std::array<int, combined.width()> storage{};
    int end = 12;
    Interval runtime(3, end);
    auto result = covering(runtime, b);
    assert(result.first() == 3);
    assert(result.last() == 12);
    assert(result.width() == 9);
    assert(storage.size() == 7);
}
