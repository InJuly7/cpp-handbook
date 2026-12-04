/* demo-meta
{
  "id": "advanced.lambdas.generic_forwarding_wrapper",
  "learned": false,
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

struct Inspect {
    int operator()(int&) const { return 1; }
    int operator()(int&&) const { return 2; }
};
struct Category {
    int operator()() & { return 3; }
    int operator()() && { return 4; }
};
int main() {
    auto invoke = [](auto&& function, auto&&... args) -> decltype(auto) {
        // 用 decltype 得到每个具名形参的声明类型, 分别转发函数对象和实参包.
        return std::forward<decltype(function)>(function)(std::forward<decltype(args)>(args)...);
    };
    int value = 7;
    Inspect inspect;
    Category category;
    assert(invoke(inspect, value) == 1 && invoke(inspect, 8) == 2);
    assert(invoke(category) == 3 && invoke(Category{}) == 4);
    auto reference = [](int& item) -> int& { return item; };
    static_assert(std::is_same<decltype(invoke(reference, value)), int&>::value, "return reference");
    // 包装器的 decltype(auto) 保留 int& 返回结果, 因而可继续修改原 value.
    invoke(reference, value) = 9;
    assert(value == 9);
}
