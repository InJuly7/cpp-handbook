/* demo-meta
{
  "id": "advanced.metaprogramming.fold_expression",
  "learned": true,
  "title": "折叠表达式",
  "standard": "c++17",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "fold_expression"
  ],
  "knowledge_points": [
    "二元折叠展开加法",
    " 初始值处理空包",
    " 逻辑与折叠的空包单位元"
  ],
  "prerequisites": [
    "advanced.metaprogramming.variadic_templates",
    "advanced.constant_evaluation.constexpr_function"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/fold.html"
  ]
}
*/

#include <cassert>

// 假设传入 1, 2, 3. 一元折叠只用参数包 values, 二元折叠还指定初始值 0.
// (... + values)      一元左折叠  ((1 + 2) + 3)
// (values + ...)      一元右折叠  (1 + (2 + 3))
// (0 + ... + values)  二元左折叠  (((0 + 1) + 2) + 3)
// (values + ... + 0)  二元右折叠  (1 + (2 + (3 + 0)))

template <class... T>
// 二元左折叠以 0 开头, 空参数包也得到 0.
constexpr int sum(T... values) {
    return (0 + ... + values);
}
template <class... T>
// && 的一元右折叠具有空包单位元 true.
constexpr bool all(T... values) {
    return (values && ...);
}
int main() {
    static_assert(sum() == 0, "empty sum");
    static_assert(sum(1, 2, 3) == 6, "sum fold");
    static_assert(all(), "empty conjunction");
    static_assert(!all(true, false, true), "conjunction fold");
}
