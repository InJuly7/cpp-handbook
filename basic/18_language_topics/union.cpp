/* demo-meta
{
  "id": "basic.18_language_topics.union",
  "learned": true,
  "title": "union 当前活动成员",
  "standard": "c++98",
  "section": "18_language_topics",
  "kind": "language",
  "tags": [
    "language_topics",
    "union"
  ],
  "prerequisites": [
    "basic.07_classes.struct"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/union.html"
  ],
  "knowledge_points": [
    "union 成员共享存储",
    "切换活动成员",
    "只读取活动成员"
  ]
}
*/

#include <cassert>

// 定义联合体 Value, 声明 int 成员 number 和 double 成员 fraction.
union Value {
    int number;
    double fraction;
};

int main() {
    Value value;  // 只读取当前活动成员, 读取非活动成员, 不一定会报错, 属于未定义行为
    value.number = 7;
    assert(value.number == 7);
    // union 成员共享存储, 写入 fraction 后它成为当前活动成员, 通常一次只能使用一个成员.
    value.fraction = 0.5;
    assert(value.fraction == 0.5);
}
