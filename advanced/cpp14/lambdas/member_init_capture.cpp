/* demo-meta
{
  "id": "advanced.lambdas.member_init_capture",
  "learned": false,
  "title": "初始化捕获保存成员值",
  "standard": "c++14",
  "section": "lambdas",
  "kind": "language",
  "tags": [
    "lambdas",
    "member_init_capture"
  ],
  "knowledge_points": [
    "捕获初始化表达式读取当前成员",
    "闭包成员名称具有独立作用域",
    "闭包返回后独立使用保存的值"
  ],
  "prerequisites": [
    "advanced.lambdas.init_capture",
    "advanced.lambdas.this_capture_lifetime"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/lambda.html"
  ]
}
*/

#include <cassert>

class Scale {
    int factor_;

   public:
    explicit Scale(int factor) : factor_(factor) {}
    // 初始化表达式读取原成员 factor_, 新闭包成员 factor 独立保存这个值.
    auto snapshot() const {
        return [factor = factor_](int value) { return value * factor; };
    }
};
auto saved_scale() {
    Scale local(4);
    return local.snapshot();
}
int main() {
    auto scale = saved_scale();
    assert(scale(3) == 12);
}
