/* demo-meta
{
  "id": "advanced.object_model.noexcept",
  "learned": false,
  "title": "noexcept 说明与查询",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "noexcept"
  ],
  "knowledge_points": [
    "noexcept 声明不抛出",
    " noexcept 表达式查询",
    " 根据被调用函数传播异常说明"
  ],
  "prerequisites": [
    "basic.04_functions.function_pointer",
    "advanced.constant_evaluation.static_assert"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/noexcept_spec.html"
  ]
}
*/

#include <cassert>

// 定义带 noexcept 异常说明的函数 safe.
int safe() noexcept { return 3; }
int ordinary() { return 5; }
template <class F>
// 内层 noexcept 查询调用是否承诺无异常, 外层把结果用作包装器的异常说明.
// 定义 call, 用 noexcept(operation()) 的查询结果作为外层 noexcept 异常说明的条件.
int call(F operation) noexcept(noexcept(operation())) {
    return operation();
}
struct Safe {
    int operator()() const noexcept { return 3; }
};
int main() {
    static_assert(noexcept(safe()), "nonthrowing declaration");
    static_assert(!noexcept(ordinary()), "potentially throwing declaration");
    static_assert(noexcept(call(Safe{})), "propagated specification");
    assert(call(Safe{}) == 3);
}
