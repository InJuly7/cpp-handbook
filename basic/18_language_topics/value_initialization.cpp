/* demo-meta
{
  "id": "basic.18_language_topics.value_initialization",
  "title": "C++03 值初始化",
  "standard": "c++03",
  "section": "18_language_topics",
  "kind": "language",
  "tags": [
    "language_topics",
    "value_initialization"
  ],
  "prerequisites": [
    "basic.07_classes.struct"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/value_initialization.html"
  ]
}
*/

#include <cassert>

struct Pair {
    int first;
    int second;
};

int main() {
    int number = int();
    Pair pair = Pair();
    assert(number == 0);
    assert(pair.first == 0 && pair.second == 0);
}
