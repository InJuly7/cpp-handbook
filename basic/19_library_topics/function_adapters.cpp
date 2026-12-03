/* demo-meta
{
  "id": "basic.19_library_topics.function_adapters",
  "title": "C++98 函数适配器",
  "standard": "c++98",
  "section": "19_library_topics",
  "kind": "library",
  "tags": [
    "library_topics",
    "function_adapters"
  ],
  "prerequisites": [
    "basic.06_pointers.address_dereference"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/functional/bind12.html"
  ]
}
*/

#include <cassert>
#include <algorithm>
#include <functional>

int main() {
    int values[] = {1, 3, 5};
    int* found = std::find_if(values, values + 3,
                            std::bind2nd(std::greater<int>(), 2));
    assert(found == values + 1);
}
