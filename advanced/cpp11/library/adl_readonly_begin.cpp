/* demo-meta
{
  "id": "advanced.library.adl_readonly_begin",
  "learned": false,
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
using std::begin;
template <class C>
// 定义 readonly_begin, 以 const 引用接收 container, 用非限定调用 begin(container) 的结果类型作为返回类型.
auto readonly_begin(const C& container) -> decltype(begin(container)) {
    return begin(container);
}
}  // namespace access
int main() {
    int array[] = {3, 5};
    std::vector<int> vector{7, 9};
    sample::Range range{{11, 13}};
    auto first = access::readonly_begin(array);
    static_assert(std::is_same<decltype(first), const int*>::value, "array const pointer");
    assert(*first == 3);
    assert(*access::readonly_begin(vector) == 7);
    assert(*access::readonly_begin(range) == 11);
}
