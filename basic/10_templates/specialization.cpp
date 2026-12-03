/* demo-meta
{
  "id": "basic.10_templates.specialization",
  "title": "类模板全特化与偏特化",
  "standard": "c++98",
  "section": "10_templates",
  "kind": "language",
  "tags": [
    "templates",
    "specialization"
  ],
  "prerequisites": [
    "basic.04_functions.overloading"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/partial_specialization.html"
  ]
}
*/

#include <cassert>

template<class T>
struct Category { enum { value = 0 }; };
template<class T>
struct Category<T*> { enum { value = 1 }; };
template<>
struct Category<int> { enum { value = 2 }; };

int main() {
    assert(Category<double>::value == 0);
    assert(Category<double*>::value == 1);
    assert(Category<int>::value == 2);
}
