/* demo-meta
{
  "id": "advanced.lambdas.bind_placeholders",
  "learned": false,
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
    auto from_base = std::bind(subtract, base, std::placeholders::_1);
    base = 20;
    int fixed = from_base(3);

    // _2 取调用的第二个实参, _1 取第一个实参.
    auto reversed = std::bind(subtract, std::placeholders::_2, std::placeholders::_1);
    int reordered = reversed(2, 7);
    assert(fixed == 7 && reordered == 5 && base == 20);
}
