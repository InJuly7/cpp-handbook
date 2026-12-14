/* demo-meta
{
  "id": "advanced.constant_evaluation.constexpr_member_mutation",
  "learned": false,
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
    // C++14 起, constexpr 成员函数不再隐含 const. add 可以修改 total_.
    constexpr void add(int value) { total_ += value; }
    constexpr int value() const { return total_; }
};

constexpr int build_total() {
    // value 在本次常量求值中创建, 因此可以调用 add 把它的 total_ 从 3 改为 7.
    Accumulator value(3);
    value.add(4);
    return value.value();
}

int main() {
    static_assert(build_total() == 7, "mutation during constant evaluation");

    // 运行时也能调用 add, 这里修改的是 main 里的另一个对象.
    Accumulator value(1);
    value.add(2);
    assert(value.value() == 3);
}
