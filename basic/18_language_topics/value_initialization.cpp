/* demo-meta
{
  "id": "basic.18_language_topics.value_initialization",
  "learned": false,
  "title": "C++03 值初始化",
  "standard": "c++03",
  "section": "18_language_topics",
  "kind": "language",
  "tags": [
    "language_topics",
    "value_initialization"
  ],
  "prerequisites": [
    "basic.07_classes.struct",
    "basic.01_values.constants"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/value_initialization.html"
  ],
  "knowledge_points": [
    "空括号值初始化",
    "标量零初始化",
    "聚合成员的值初始化"
  ]
}
*/

#include <cassert>

struct Pair {
    int first;
    int second;
};

int main() {
    // 空括号值初始化使标量为零; 这里的聚合成员也分别得到零值.
    int number = int();
    Pair pair = Pair();
    assert(number == 0);
    assert(pair.first == 0 && pair.second == 0);
}
