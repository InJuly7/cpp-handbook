/* demo-meta
{
  "id": "advanced.type_system.alias_dependent_types",
  "learned": true,
  "title": "别名模板与依赖类型名称",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "alias_dependent_types"
  ],
  "knowledge_points": [
    "using 为函数指针提供别名",
    "别名模板直接命名一族类型",
    "嵌套依赖类型使用 typename",
    "去除引用后再去除 const"
  ],
  "prerequisites": [
    "advanced.type_system.type_aliases",
    "basic.10_templates.dependent_typename",
    "basic.04_functions.function_pointer",
    "basic.14_containers.list",
    "advanced.metaprogramming.type_traits"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/type_alias.html",
    "https://en.cppreference.com/w/cpp/types/remove_cv.html"
  ]
}
*/

#include <cassert>
#include <list>
#include <type_traits>

template <class T>
using List = std::list<T>;
template <class T>
struct Legacy {
    typedef std::list<T> type;
};
template <class T>
struct Group {
    // 将 direct 声明为 List<T> 类型; nested 通过 typename 使用依赖的嵌套类型 Legacy<T>::type.
    List<T> direct;
    typename Legacy<T>::type nested;
    // List<T> 仍依赖 T, 但已知它命名的是类型.
};
template <class T>
// 先去引用再去 const, 因为引用类型自身没有可供 remove_const 去除的顶层 const.
using Plain = typename std::remove_const<typename std::remove_reference<T>::type>::type;
// 将 Transform 定义为函数指针的类型别名, 所指函数接收并返回 int.
// using 为函数指针提供别名,
using Transform = int (*)(int);
int triple(int value) { return value * 3; }
int main() {
    Group<int> group;
    group.direct.push_back(2);
    group.nested.push_back(4);
    Transform apply = triple;
    static_assert(std::is_same<Plain<const int&>, int>::value, "composed traits");
    assert(group.direct.front() == 2 && group.nested.front() == 4);
    assert(apply(3) == 9);
}
