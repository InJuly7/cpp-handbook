/* demo-meta
{
  "id": "advanced.object_model.member_templates_special_members",
  "learned": true,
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
    // C++ 把拷贝构造和拷贝赋值这两种特殊成员定义为普通的非模板成员,
    // 所以声明的两个模板不会阻止编译器隐式声明 Record 的拷贝和移动操作
    // 成员模板与特殊成员分开, 这里仍会隐式生成拷贝和移动操作.
    // 定义 Record 的构造函数模板, 形参为 const T&.
    template <class T>
    explicit Record(const T&) : route(1) {}
    // 定义赋值运算符模板, 形参为 const T&;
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
    assert(original.route == 1);
    original.route = 9;
    // 匹配同样好时优先使用非模板的隐式拷贝构造, route 因而复制为 9.
    // 匹配构造函数模板: T --> Record
    // 匹配隐式拷贝构造: Record(const Record& other)
    Record copied(original);
    assert(copied.route == 9);
    Record assigned(0);
    // 拷贝赋值
    assigned = original;
    assert(assigned.route == 9);
    // 赋值运算符
    assigned = 3;
    assert(assigned.route == 2);
    // 移动构造
    Record moved(std::move(original));
    assert(moved.route == 9);

}
