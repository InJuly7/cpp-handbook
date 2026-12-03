/* demo-meta
{
  "id": "basic.12_organization.preprocessor",
  "title": "宏与条件编译",
  "standard": "c++98",
  "section": "12_organization",
  "kind": "language",
  "tags": [
    "organization",
    "preprocessor"
  ],
  "prerequisites": [
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/preprocessor/conditional.html"
  ]
}
*/

#include <cassert>

#define HANDBOOK_COUNT 3
#if HANDBOOK_COUNT > 2
const int selected = 7;
#else
const int selected = 0;
#endif
#undef HANDBOOK_COUNT

int main() {
    assert(selected == 7);
}
