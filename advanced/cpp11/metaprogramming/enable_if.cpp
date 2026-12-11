/* demo-meta
{
  "id": "advanced.metaprogramming.enable_if",
  "learned": true,
  "title": "enable_if 与条件重载",
  "standard": "c++11",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "enable_if"
  ],
  "knowledge_points": [
    "根据类型条件生成返回类型",
    " 替换失败移除候选",
    " 选择整数或浮点重载"
  ],
  "prerequisites": [
    "advanced.metaprogramming.type_traits",
    "basic.04_functions.overloading",
    "basic.10_templates.function_template"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/types/enable_if.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

template <class T>
// 条件为 true 时产生 int 返回类型; 为 false 时缺少 type, 替换失败并移除候选.
// 用 std::enable_if 检查 std::is_integral<T>::value, 以其成员类型 type 作为 category 的返回类型.
typename std::enable_if<std::is_integral<T>::value, int>::type category(T) {
    return 1;
}
template <class T>
typename std::enable_if<std::is_floating_point<T>::value, float>::type category(T) {
    return 2.0;
}
int main() {
    // T: int
    // std::enable_if<true, int>::type == int
    assert(category(3) == 1);
    // T 推导为 double.
    // std::enable_if<false, int>::type 没有 type, SFINAE: 当前重载替换失败, 移除候选, 继续检查其他重载
    assert(std::is_floating_point<double>::value == true);
    assert(category(0.5) == 2.0);
}
