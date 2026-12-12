/* demo-meta
{
  "id": "advanced.lambdas.bind_placeholders",
  "learned": true,
  "title": "bind 固定参数与占位符",
  "standard": "c++11",
  "section": "lambdas",
  "kind": "library",
  "tags": [
    "lambdas",
    "bind"
  ],
  "knowledge_points": [
    "绑定对象保存普通实参的值",
    "占位符按调用位置选择实参",
    "调换占位符可改变实参顺序"
  ],
  "prerequisites": [
    "advanced.type_system.auto_deduction",
    "basic.04_functions.function_pointer",
    "basic.15_algorithms.functor_transform"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/functional/bind.html",
    "https://en.cppreference.com/w/cpp/utility/functional/placeholders.html"
  ]
}
*/

#include <cassert>
#include <functional>

int subtract(int left, int right) { return left - right; }

int main() {
    int base = 10;
    // 将 base 的值和占位符 _1 绑定给 subtract, 用生成的可调用对象初始化 from_base.
    // subtract(base, _1)
    auto from_base = std::bind(subtract, base, std::placeholders::_1);

    // 修改前, from_base(3) 相当于 subtract(10, 3).
    // _1 取第一个实参 3
    const int fixed_before = from_base(3);
    assert(base == 10);
    assert(fixed_before == 7);

    base = 20;

    // 修改后, from_base 仍使用绑定时保存的 10.
    const int fixed_after = from_base(3);
    assert(base == 20);
    assert(fixed_after == 7);

    // _2 对应 subtract 的形参 left, _1 对应形参 right.
    // subtract(_2, _1)
    auto reversed = std::bind(subtract, std::placeholders::_2, std::placeholders::_1);
    // _2 取第二个实参 7, _1 取第一个实参 2, 因此 reversed(2, 7) 相当于 subtract(7, 2).
    int reordered = reversed(2, 7);
    assert(reordered == 5);
}
