/* demo-meta
{
  "id": "basic.10_templates.non_type_parameter",
  "learned": true,
  "title": "非类型模板参数与数组引用",
  "standard": "c++98",
  "section": "10_templates",
  "kind": "language",
  "tags": [
    "templates",
    "non_type_parameter"
  ],
  "prerequisites": [
    "basic.10_templates.function_template",
    "basic.05_arrays.array",
    "basic.04_functions.reference_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/template_parameters.html"
  ],
  "knowledge_points": [
    "整型非类型模板参数",
    "数组引用形参",
    "从实参数组推导长度"
  ]
}
*/

#include <cassert>
#include <cstddef>

// 定义函数模板 count_of, T 是类型模板形参, N 是 std::size_t 类型的非类型模板形参.
// 函数形参是含 N 个 const T 元素的数组的左值引用, 这里省略了形参名.
// 数组引用保留数组类型, T 推导元素类型, N 推导元素个数.
template <class T, std::size_t N>
std::size_t count_of(const T (&)[N]) {
    return N;
}

int main() {
    int values[3] = {1, 2, 3};
    char text[] = "cat";
    // 形参 const T (&)[N], 实参 int[3] --> T: int, N: 3
    assert(count_of(values) == 3);
    // 形参 const T (&)[N], 实参 char[4] --> T: char, N: 4
    assert(count_of(text) == 4);
}
