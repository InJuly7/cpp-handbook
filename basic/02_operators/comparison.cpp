/* demo-meta
{
  "id": "basic.02_operators.comparison",
  "learned": true,
  "title": "比较与逻辑运算",
  "standard": "c++98",
  "section": "02_operators",
  "kind": "language",
  "tags": [
    "operators",
    "comparison"
  ],
  "prerequisites": [
    "basic.01_values.fundamental_types"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/operator_comparison.html"
  ],
  "knowledge_points": [
    "相等与不等",
    "大小比较",
    "逻辑与, 或, 非"
  ]
}
*/

#include <cassert>

int main() {
    int score = 80;
    // score == 80 和 score != 60 分别读作判断 score 是否等于 80, 是否不等于 60.
    assert(score == 80);
    assert(score != 60);
    // && 要求两边都成立, || 要求至少一边成立, ! 取反.
    assert(score > 60 && score < 90);
    assert(score >= 80 && score <= 80);
    assert(score < 60 || score == 80);
    assert(!(score < 60));
}
