/* demo-meta
{
  "id": "advanced.type_system.decltype_expression_categories",
  "learned": true,
  "title": "decltype 的成员名称与值类别规则",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "decltype_expression_categories"
  ],
  "knowledge_points": [
    "未加括号的成员访问采用成员声明类型",
    "带括号的左值表达式得到左值引用",
    "亡值表达式得到右值引用",
    "纯右值表达式得到普通值类型"
  ],
  "prerequisites": [
    "advanced.type_system.decltype",
    "advanced.object_model.value_categories",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/decltype.html"
  ]
}
*/

#include <cassert>
#include <type_traits>
#include <utility>

struct Item {
    int value;
};
int main() {
    Item item{7};
    const Item fixed{9};
    // decltype(item.value) 查询成员声明类型; decltype((item.value)) 按左值表达式得到 int&.
    static_assert(std::is_same<decltype(item.value), int>::value, "declared member type");
    // 未加括号的成员访问取声明类型 int; 加括号后才按表达式保留 const 和左值性质.
    static_assert(std::is_same<decltype(fixed.value), int>::value, "member declaration");
    static_assert(std::is_same<decltype((fixed.value)), const int&>::value, "const lvalue");
    assert(fixed.value == 9);
    // 一般表达式按类别映射: 左值为 T&, 将亡值为 T&&, 纯右值为 T.
    // 具名表达式值类型是 左值引用
    static_assert(std::is_same<decltype((item.value)), int&>::value, "lvalue expression");
    // 对将亡值 std::move(item).value 应用 decltype 得到 int&&;
    static_assert(std::is_same<decltype((std::move(item).value)), int&&>::value, "xvalue expression");
    // 对纯右值 item.value + 1 应用 decltype 得到 int.
    static_assert(std::is_same<decltype(item.value + 1), int>::value, "prvalue expression");
    // int&
    decltype((item.value)) alias = item.value;
    alias = 11;
    assert(item.value == 11);
    // std::move(item) 是将亡值表达式, 仍指代原来的 item.
    // 通过它访问普通成员 value, 整个 std::move(item).value 也是将亡值.
    // 用将亡值表达式 std::move(item).value 初始化 int 右值引用 _value.
    // 该表达式仍指代原来的 item.value, _value 直接绑定到这个成员.
    int&& _value = std::move(item).value;
    // 用名字 _value 访问时是左值表达式, 赋值会把 item.value 改成 30.
    _value = 30;
    assert(item.value == 30);
}
