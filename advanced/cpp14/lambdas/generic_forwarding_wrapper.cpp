/* demo-meta
{
  "id": "advanced.lambdas.generic_forwarding_wrapper",
  "learned": true,
  "title": "泛型 Lambda 转发可调用对象和参数",
  "standard": "c++14",
  "section": "lambdas",
  "kind": "language",
  "tags": [
    "lambdas",
    "generic_forwarding_wrapper"
  ],
  "knowledge_points": [
    "decltype(param) 提供转发所需的引用类型",
    "参数包逐项保留值类别",
    "可调用对象自身的值类别同样被保留",
    "decltype(auto) 保留调用结果引用"
  ],
  "prerequisites": [
    "advanced.lambdas.generic_lambda",
    "advanced.type_system.decltype_auto",
    "advanced.object_model.reference_collapsing"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/forward.html"
  ]
}
*/

#include <cassert>
#include <type_traits>
#include <utility>

// Inspect: 根据传入实参的值类别选择重载
struct Inspect {
    int operator()(int&) const { return 1; }
    int operator()(int&&) const { return 2; }
};

// Category: 根据调用对象自身的值类别选择重载
// 选择 operator() 的重载时, 用 . 左侧的表达式匹配隐式对象参数.
struct Category {
    int operator()() & { return 3; }
    int operator()() && { return 4; }
};
int main() {
    // invoke 用转发引用接收可调用对象 function 和参数包 args.
    // function 可以是函数指针, Lambda, 重载了 operator() 的函数对象.
    auto invoke = [](auto&& function, auto&&... args) -> decltype(auto) {
        // decltype 取各形参的声明类型, 供 std::forward 还原实参的值类别.
        // 调用转发后的 function, 用 ... 展开并转发每个实参.
        return std::forward<decltype(function)>(function)(std::forward<decltype(args)>(args)...);
    };
    int value = 7;
    Inspect inspect;
    Category category;

    // 转发实参时, value 是左值, 匹配 int&. 8 是右值, 匹配 int&&.
    assert(invoke(inspect, value) == 1 && invoke(inspect, 8) == 2);
    // 转发函数对象时, category 匹配 operator()() &, Category{} 匹配 operator()() &&.
    assert(invoke(category) == 3 && invoke(Category{}) == 4);

    // reference 返回 int&,
    // invoke 的 decltype(auto) 保留这个引用.
    auto reference = [](int& item) -> int& { return item; };
    static_assert(std::is_same<decltype(invoke(reference, value)), int&>::value, "return reference");
    // 通过返回的引用把 value 改为 9.
    assert(value == 7);
    invoke(reference, value) = 9;
    assert(value == 9);
}
