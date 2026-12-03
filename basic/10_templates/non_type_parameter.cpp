/* demo-meta
{
  "id": "basic.10_templates.non_type_parameter",
  "title": "非类型模板参数与数组引用",
  "standard": "c++98",
  "section": "10_templates",
  "kind": "language",
  "tags": [
    "templates",
    "non_type_parameter"
  ],
  "prerequisites": [
    "basic.04_functions.overloading"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/template_parameters.html"
  ]
}
*/

#include <cassert>
#include <cstddef>

template<class T, std::size_t N>
std::size_t count_of(const T (&)[N]) { return N; }

int main() {
    int values[3] = {1, 2, 3};
    char text[] = "cat";
    assert(count_of(values) == 3);
    assert(count_of(text) == 4);
}
