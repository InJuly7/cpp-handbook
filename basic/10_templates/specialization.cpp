/* demo-meta
{
  "id": "basic.10_templates.specialization",
  "learned": true,
  "title": "类模板全特化与偏特化",
  "standard": "c++98",
  "section": "10_templates",
  "kind": "language",
  "tags": [
    "templates",
    "specialization"
  ],
  "prerequisites": [
    "basic.10_templates.class_template",
    "basic.01_values.enum_typedef"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/partial_specialization.html"
  ],
  "knowledge_points": [
    "类模板主模板",
    "指针类型偏特化",
    "int 全特化",
    "用枚举常量区分类别"
  ]
}
*/

#include <cassert>

// 定义类模板 Category 的主模板, T 是类型模板形参.
template <class T>
struct Category {
    enum { value = 0 };
};
template <class T>
// 为 Category<T*> 定义类模板偏特化.
// 偏特化匹配各种指针类型, T 继续由所指类型决定.
struct Category<T*> {
    enum { value = 1 };
};
template <>
// 用 template <> 为 Category<int> 定义全特化.
// 全特化只匹配 int; 其他类型落入主模板.
struct Category<int> {
    enum { value = 2 };
};

int main() {
    // 模板形参 T, 模板实参 double --> T: double, 使用主模板
    assert(Category<double>::value == 0);
    // 偏特化模式 T*, 模板实参 double* --> T: double, 使用指针偏特化
    assert(Category<double*>::value == 1);
    // 全特化模式 int, 模板实参 int --> 使用 int 全特化, 没有待推导的 T
    assert(Category<int>::value == 2);
}
