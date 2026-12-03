/* demo-meta
{
  "id": "basic.12_organization.static_local",
  "title": "局部静态变量",
  "standard": "c++98",
  "section": "12_organization",
  "kind": "language",
  "tags": [
    "organization",
    "static_local"
  ],
  "prerequisites": [
    "basic.04_functions.value_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/storage_duration.html"
  ]
}
*/

#include <cassert>

int next_number() {
    static int number = 0;
    return ++number;
}

int main() {
    int first = next_number();
    int second = next_number();
    assert(first == 1 && second == 2);
}
