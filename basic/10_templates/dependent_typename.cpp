/* demo-meta
{
  "id": "basic.10_templates.dependent_typename",
  "title": "依赖类型与 typename",
  "standard": "c++98",
  "section": "10_templates",
  "kind": "language",
  "tags": [
    "templates",
    "dependent_typename"
  ],
  "prerequisites": [
    "basic.04_functions.overloading"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/dependent_name.html"
  ]
}
*/

#include <cassert>
#include <vector>

template<class Container>
typename Container::value_type first(const Container& values) {
    return values.front();
}

int main() {
    std::vector<int> values(2, 7);
    assert(first(values) == 7);
}
