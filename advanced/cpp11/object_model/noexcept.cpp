/* demo-meta
{
  "id": "advanced.object_model.noexcept",
  "learned": true,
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

// C++ 关键字 noexcept
// 定义带 noexcept 异常说明的函数 safe.
int safe() noexcept { return 3; }
int ordinary() { return 5; }
template <class F>
// F: Safe, operator 是 Safe 类型的形参对象
// 内层 noexcept 查询调用是否承诺无异常, 外层把结果用作包装器的异常说明.
// 定义 call, 用 noexcept(operation()) 的查询结果作为外层 noexcept 异常说明的条件.
// true: operator() 不会抛出异常--> call 函数写下 noexcept,
// false: 会抛出异常 --> noexcept(call) false, call 也会抛出异常
int call(F operation) noexcept(noexcept(operation())) {
    return operation();
}
struct Safe {
    // 声明了一个函数调用运算符,没有显式参数,返回 int,const 对象也可以调用
    int operator()() const noexcept { return 3; }
};
int main() {
    // 列表初始化创建临时对象 Safe{}, 赋值给 safe
    const Safe safe_ = Safe{};
    // 调用 sf.operator()()
    assert(safe_() == 3);
    // sf.operator()() 不会抛出异常
    assert(noexcept(safe_()));
    // noexcept 查询表达式是否可能抛出异常, true: 不会有抛出异常, false: 会抛出异常
    static_assert(noexcept(safe()), "nonthrowing declaration");
    static_assert(!noexcept(ordinary()), "potentially throwing declaration");
    // 形参 F, 实参 Safe{}: Safe对象 --> F: Safe
    static_assert(noexcept(call(Safe{})), "propagated specification");
    assert(call(Safe{}) == 3);
}
