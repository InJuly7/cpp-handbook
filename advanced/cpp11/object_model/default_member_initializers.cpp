/* demo-meta
{
  "id": "advanced.object_model.default_member_initializers",
  "learned": false,
  "title": "默认成员初始化器",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "default_member_initializers"
  ],
  "knowledge_points": [
    "在成员声明处提供初始值",
    " 构造函数初始化列表覆盖默认值",
    " 默认值用于其余成员"
  ],
  "prerequisites": [
    "basic.07_classes.constructor",
    "advanced.object_model.defaulted_functions"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/data_members.html"
  ]
}
*/

#include <cassert>

class Settings {
   public:
    // 在成员声明处为 count 和 enabled 分别提供默认成员初始值 3 和 true.
    int count = 3;
    bool enabled = true;
    Settings() = default;
    // 初始化列表中的 count 覆盖成员默认初值, enabled 继续采用声明处初值.
    explicit Settings(int value) : count(value) {}
};
int main() {
    Settings initial;
    Settings custom(7);
    assert(initial.count == 3 && initial.enabled);
    assert(custom.count == 7 && custom.enabled);
}
