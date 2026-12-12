/* demo-meta
{
  "id": "advanced.object_model.forwarding_initializer_lists",
  "learned": true,
  "title": "花括号转发前提供明确类型",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "forwarding_initializer_lists"
  ],
  "knowledge_points": [
    "目标参数类型可直接引导花括号构造",
    "普通转发引用无法从裸列表推导 T",
    "initializer_list 对象提供可推导类型",
    "明确构造容器也可转发"
  ],
  "prerequisites": [
    "advanced.object_model.perfect_forwarding",
    "advanced.type_system.auto_brace_deduction"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/template_argument_deduction.html"
  ]
}
*/

#include <cassert>
#include <initializer_list>
#include <numeric>
#include <utility>
#include <vector>

int total(const std::vector<int>& values) { return std::accumulate(values.begin(), values.end(), 0); }
template <class T>
int relay(T&& values) {
    return total(std::forward<T>(values));
}
int main() {
    // 普通接口已有 vector 目标类型, 花括号可据此构造参数所需的临时对象.
    // {2, 4, 6} 列表初始化临时 std::vector<int>, 再绑定到 const std::vector<int>& 形参 values.
    int direct = total({2, 4, 6});
    assert(direct == 12);
    // auto --> std::initializer_list<int>
    auto list = {2, 4, 6};
    // 转发入口需要有类型的表达式才能推导 T.
    // 用列表对象 list 调用 relay; T 推导为 std::initializer_list<int>&.
    int typed_list = relay(list);
    assert(typed_list == 12);
    // 用显式构造的 vector<int> 调用 relay, T 推导为 std::vector<int>
    int typed_container = relay(std::vector<int>{2, 4, 6});
    assert(typed_container == 12);
    /*
     * 错误用法, 不执行:
     * 裸花括号不能为普通转发引用形参 T&& 推导 T.
     * 裸花括号本身没有类型, 其中的三个元素都是 int.
     * GCC 14 诊断示例:
     * no matching function for call to 'relay(<brace-enclosed initializer list>)'
     * relay({2, 4, 6});
     */
}
