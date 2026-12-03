/* demo-meta
{
  "id": "basic.10_templates.function_template",
  "title": "函数模板与参数推导",
  "standard": "c++98",
  "section": "10_templates",
  "kind": "language",
  "tags": [
    "templates",
    "function_template"
  ],
  "prerequisites": [
    "basic.04_functions.overloading"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/function_template.html"
  ]
}
*/

#include <cassert>

template<class T>
T larger(T a, T b) { return a < b ? b : a; }

int main() {
    assert(larger(2, 5) == 5);
    assert(larger(1.5, 0.5) == 1.5);
    assert(larger<double>(2, 3.5) == 3.5);
}
