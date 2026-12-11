/* demo-meta
{
  "id": "advanced.library.adl_readonly_begin",
  "learned": true,
  "title": "通过 ADL 获取只读范围起点",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "adl_readonly_begin"
  ],
  "knowledge_points": [
    "const 引用让普通容器产生只读迭代器",
    "std::begin 支持原生数组",
    "非限定调用通过 ADL 找到自由函数"
  ],
  "prerequisites": [
    "basic.12_organization.namespaces",
    "advanced.type_system.trailing_return",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/iterator/begin.html"
  ]
}
*/

#include <cassert>
#include <iterator>
#include <type_traits>
#include <vector>

namespace sample {
struct Range {
    int values[2];
};
const int* begin(const Range& range) { return range.values; }
}  // namespace sample

namespace access {
// 引入标准重载, 再用非限定 begin(container) 让 ADL 补充容器命名空间的重载.
// 将 std::begin 的重载引入当前作用域.
using std::begin;
template <class C>
// 定义 readonly_begin, 以 const 引用接收 container, 用非限定调用 begin(container) 的结果类型作为返回类型.
auto readonly_begin(const C& container) -> decltype(begin(container)) {
    // 把 std::begin 的重载纳入候选.
    // 因为函数名前没有 std:: (非限定调用), 编译器会根据实参类型到关联的命名空间找同名函数, 即 ADL (实参依赖查找).
    // 若改为限定调用 std::begin(container), 则不进行 ADL.
    // 非限定调用会结合普通查找与 ADL, 按实际实参类型补充候选函数.
    return begin(container);
}
}  // namespace access

int main() {
    int array[] = {3, 5};
    static_assert(std::is_same<decltype(std::begin(array)), int*>::value, "std::begin array");
    // auto --> const int*
    auto first = access::readonly_begin(array);
    assert(*first == 3);
    // 类型模板参数 C 推导为 int[2], 数组长度也得到保留.
    static_assert(std::is_same<decltype(first), const int*>::value, "array const pointer");

    std::vector<int> vector{7, 9};
    // C --> std::vector<int>, 返回类型 std::vector<int>::const_iterator
    static_assert(std::is_same<decltype(access::readonly_begin(vector)), std::vector<int>::const_iterator>::value, "std::begin vector");
    assert(*access::readonly_begin(vector) == 7);

    // C 推导为 sample::Range, ADL 找到 sample::begin.
    sample::Range range{{11, 13}};
    assert(*access::readonly_begin(range) == 11);
}
