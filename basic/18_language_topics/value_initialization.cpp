/* demo-meta
{
  "id": "basic.18_language_topics.value_initialization",
  "learned": true,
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
    // 对 int 进行值初始化, 用所得值复制初始化 number; 再用 Pair() 值初始化表达式初始化 pair.
    // 空括号值初始化使标量为零; 这里的聚合成员也分别得到零值.
    int number = int();
    Pair pair = Pair();
    assert(number == 0);
    assert(pair.first == 0 && pair.second == 0);
    // Pair 也是聚合体, 使用空的聚合初始化列表时两个 int 成员均初始化为 0.
    Pair pair_ = {};
    assert(pair_.first == 0 && pair_.second == 0);
}
