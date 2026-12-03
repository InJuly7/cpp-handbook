/* demo-meta
{
  "id": "basic.16_utilities.pair",
  "title": "pair 与字典序比较",
  "standard": "c++98",
  "section": "16_utilities",
  "kind": "library",
  "tags": [
    "utilities",
    "pair"
  ],
  "prerequisites": [
    "basic.01_values.fundamental_types"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/pair.html"
  ]
}
*/

#include <cassert>
#include <utility>

int main() {
    std::pair<int, char> first = std::make_pair(1, 'b');
    std::pair<int, char> second = std::make_pair(2, 'a');
    assert(first.first == 1 && first.second == 'b');
    assert(first < second);
    second.first = 1;
    assert(second < first);
}
