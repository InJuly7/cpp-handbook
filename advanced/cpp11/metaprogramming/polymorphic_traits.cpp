/* demo-meta
{
  "id": "advanced.metaprogramming.polymorphic_traits",
  "learned": true,
  "title": "多态类型的标准性质查询",
  "standard": "c++11",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "polymorphic_traits"
  ],
  "knowledge_points": [
    "is_polymorphic 检查虚函数性质",
    "继承保留多态性质",
    "has_virtual_destructor 检查虚析构接口"
  ],
  "prerequisites": [
    "advanced.metaprogramming.type_traits",
    "basic.09_inheritance.virtual_function"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/types/is_polymorphic.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

struct Plain {
    int value;
};
struct Interface {
    virtual ~Interface() {}
};
struct Concrete : Interface {};
int main() {
    // 类只要声明或继承了至少一个虚函数, 就是多态类, polymorphism 是多态
    static_assert(!std::is_polymorphic<Plain>::value, "ordinary class");
    static_assert(std::is_polymorphic<Interface>::value, "virtual interface");
    // 继承的虚函数也赋予多态性质, 虚析构性质可由另一项萃取单独查询.
    // 类型萃取 (type traits) 可用于在编译期查询类型属性.
    // 用 std::is_polymorphic 检查 Concrete 是否为多态类型, 用 std::has_virtual_destructor 检查其虚析构函数.
    static_assert(std::is_polymorphic<Concrete>::value, "inherited virtual interface");
    static_assert(std::has_virtual_destructor<Concrete>::value, "virtual destructor");
    static_assert(std::has_virtual_destructor<Interface>::value, "virtual destructor");
}
