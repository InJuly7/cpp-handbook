/* demo-meta
{
  "id": "advanced.lambdas.member_init_capture",
  "learned": true,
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

    auto snapshot() const {
        // [factor = factor_] 读取当前对象的 factor_, 把它的值保存到闭包里的 factor.
        return [factor = factor_](int value) { return value * factor; };
    }
};
auto saved_scale() {
    Scale local(4);
    return local.snapshot();
}
int main() {
    auto scale = saved_scale();
    // saved_scale 返回后 local 已销毁. scale(3) 用保存的 (local.factor_) 4 计算 3 * 4, 无需访问 local.
    assert(scale(3) == 12);
}
