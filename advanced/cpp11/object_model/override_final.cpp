/* demo-meta
{
  "id": "advanced.object_model.override_final",
  "learned": false,
  "title": "override 与 final",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "override_final"
  ],
  "knowledge_points": [
    "override 检查虚函数重写",
    " final 结束继承",
    " 基类引用的动态分派"
  ],
  "prerequisites": [
    "basic.09_inheritance.virtual_function",
    "advanced.object_model.defaulted_functions"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/virtual.html"
  ]
}
*/

#include <cassert>

struct Base {
    virtual ~Base() = default;
    virtual int value() const { return 1; }
};
// final 类终止后续继承; override 在编译期核对成员是否确实重写基类虚函数.
struct Derived final : Base {
    int value() const override { return 2; }
};
int main() {
    Derived derived;
    const Base& base = derived;
    assert(base.value() == 2);
}
