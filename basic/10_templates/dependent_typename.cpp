/* demo-meta
{
  "id": "basic.10_templates.dependent_typename",
  "learned": false,
  "title": "依赖类型与 typename",
  "standard": "c++98",
  "section": "10_templates",
  "kind": "language",
  "tags": [
    "templates",
    "dependent_typename"
  ],
  "prerequisites": [
    "basic.10_templates.class_template",
    "basic.14_containers.vector"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/dependent_name.html"
  ],
  "knowledge_points": [
    "依赖于模板参数的嵌套类型",
    "typename 消歧义",
    "使用容器 value_type"
  ]
}
*/

#include <cassert>
#include <vector>

template <class Container>
// 用 typename Container::value_type 声明函数模板 first 的返回类型.
// Container::value_type 依赖模板参数, 用 typename 明确它是类型名.
typename Container::value_type first(const Container& values) {
    return values.front();
}

int main() {
    std::vector<int> values(2, 7);
    assert(first(values) == 7);
}
