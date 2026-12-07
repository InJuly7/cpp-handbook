/* demo-meta
{
  "id": "advanced.object_model.conditional_swap_noexcept",
  "learned": false,
  "title": "交换操作传播条件 noexcept",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "conditional_swap_noexcept"
  ],
  "knowledge_points": [
    "ADL 选择类型自带的 swap",
    "noexcept 表达式查询所选操作",
    "包装函数传播异常保证",
    "数组交换依赖元素交换"
  ],
  "prerequisites": [
    "advanced.object_model.noexcept",
    "basic.12_organization.namespaces",
    "advanced.library.adl_readonly_begin"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/algorithm/swap.html"
  ]
}
*/

#include <cassert>
#include <utility>

namespace sample {
struct Safe {
    int value;
};
struct Risky {
    int value;
};
void swap(Safe& a, Safe& b) noexcept { std::swap(a.value, b.value); }
void swap(Risky& a, Risky& b) noexcept(false) { std::swap(a.value, b.value); }
}  // namespace sample
using std::swap;
// 非限定 swap 经 ADL 选择类型自己的重载, noexcept 同时查询这一选择的异常保证.
template <class T>
// 定义 exchange, 用非限定调用 swap(a, b) 的 noexcept 查询结果指定异常说明.
void exchange(T& a, T& b) noexcept(noexcept(swap(a, b))) {
    swap(a, b);
}
int main() {
    sample::Safe a{2}, b{4};
    sample::Risky c{6}, d{8};
    static_assert(noexcept(exchange(a, b)), "propagated guarantee");
    static_assert(!noexcept(exchange(c, d)), "potentially throwing interface");
    sample::Safe left[] = {{1}, {3}}, right[] = {{5}, {7}};
    static_assert(noexcept(std::swap(left, right)), "element swap guarantee");
    exchange(a, b);
    exchange(c, d);
    std::swap(left, right);
    assert(a.value == 4 && b.value == 2 && c.value == 8 && d.value == 6);
    assert(left[1].value == 7 && right[1].value == 3);
}
