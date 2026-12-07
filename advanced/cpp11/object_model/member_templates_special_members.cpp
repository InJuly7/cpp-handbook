/* demo-meta
{
  "id": "advanced.object_model.member_templates_special_members",
  "learned": false,
  "title": "成员模板与隐式特殊成员",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "member_templates_special_members"
  ],
  "knowledge_points": [
    "构造函数模板不是拷贝构造函数",
    "赋值模板不是拷贝赋值函数",
    "隐式拷贝重载在同样匹配时优先于模板",
    "成员模板保留特殊成员生成条件"
  ],
  "prerequisites": [
    "basic.10_templates.function_template",
    "advanced.object_model.defaulted_functions",
    "advanced.object_model.move_semantics",
    "advanced.metaprogramming.type_traits"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/copy_constructor.html"
  ]
}
*/

#include <cassert>
#include <type_traits>
#include <utility>

struct Record {
    int route;
    // 成员模板与特殊成员分开, 这里仍会隐式生成拷贝和移动操作.
    template <class T>
    // 定义 Record 的构造函数模板, 形参为 const T&; 下方还定义同类形参的赋值运算符模板.
    explicit Record(const T&) : route(1) {}
    template <class T>
    Record& operator=(const T&) {
        route = 2;
        return *this;
    }
};
int main() {
    static_assert(std::is_copy_constructible<Record>::value, "implicit copy constructor");
    static_assert(std::is_copy_assignable<Record>::value, "implicit copy assignment");
    Record original(7);
    original.route = 9;
    // 匹配同样好时优先使用非模板的隐式拷贝构造, route 因而复制为 9.
    Record copied(original);
    Record assigned(0);
    assigned = original;
    Record moved(std::move(original));
    assert(copied.route == 9 && assigned.route == 9 && moved.route == 9);
    assigned = 3;
    assert(assigned.route == 2);
}
