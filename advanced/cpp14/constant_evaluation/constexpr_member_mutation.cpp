/* demo-meta
{
  "id": "advanced.constant_evaluation.constexpr_member_mutation",
  "learned": true,
  "title": "constexpr 成员函数修改对象",
  "standard": "c++14",
  "section": "constant_evaluation",
  "kind": "language",
  "tags": [
    "constant_evaluation",
    "constexpr_member_mutation"
  ],
  "knowledge_points": [
    "非 const 的 constexpr 成员函数",
    "常量求值过程中修改局部对象",
    "返回修改后的状态",
    "同一接口的运行期调用"
  ],
  "prerequisites": [
    "advanced.constant_evaluation.constexpr_class",
    "advanced.constant_evaluation.relaxed_constexpr"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/constexpr.html"
  ]
}
*/

#include <cassert>

class Accumulator {
    int total_;

   public:
    constexpr Accumulator(int initial) : total_(initial) {}
    // C++11 中,constexpr 非静态成员函数(构造函数除外)隐含 const
    // C++14 起, constexpr 成员函数不再隐含 const. add 可以修改 total_.
    // constexpr:允许在满足条件时进行编译期求值.const:限制成员函数对当前对象的修改.
    constexpr void add(int value) { total_ += value; }
    constexpr int value() const { return total_; }  // 不能修改 total_
};

constexpr int build_total() {
    // value 在本次常量求值中创建, 因此可以调用 add 把它的 total_ 从 3 改为 7.
    Accumulator value(3);
    value.add(4);
    return value.value();
}

int main() {
    static_assert(build_total() == 7, "mutation during constant evaluation");

    // 也可在普通运行期上下文中调用 add.
    Accumulator value(1);
    value.add(2);
    assert(value.value() == 3);
}
