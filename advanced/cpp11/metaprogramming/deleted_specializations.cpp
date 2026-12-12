/* demo-meta
{
  "id": "advanced.metaprogramming.deleted_specializations",
  "learned": true,
  "title": "删除函数模板的特定实例",
  "standard": "c++11",
  "section": "metaprogramming",
  "kind": "language",
  "tags": [
    "metaprogramming",
    "deleted_specializations"
  ],
  "knowledge_points": [
    "显式特化可声明为 delete",
    "const void* 使 T 推导为 const void, 与 void* 对应不同的特化.",
    "成员模板在命名空间中声明删除特化"
  ],
  "prerequisites": [
    "advanced.object_model.deleted_functions",
    "basic.10_templates.specialization",
    "advanced.metaprogramming.declval",
    "advanced.metaprogramming.integral_constant",
    "advanced.type_system.nullptr",
    "advanced.type_system.trailing_return"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/template_specialization.html"
  ]
}
*/

#include <cassert>
#include <type_traits>
#include <utility>

template <class T>
bool readable(T* pointer) {
    return pointer != nullptr;
}
// 分别删除特定模板实参的特化, const void 与 void 对应两个独立特化.
template <>
// 将 readable<void> 的显式特化定义为删除函数.
bool readable<void>(void*) = delete;
template <>
// const void* 使 T 推导为 const void, 与 void* 对应不同的特化.
bool readable<const void>(const void*) = delete;
template <>
bool readable<char>(char*) = delete;
template <>
bool readable<const char>(const char*) = delete;
struct Reader {
    template <class T>
    bool accepts(T* pointer) const {
        return pointer != nullptr;
    }
};
// 成员函数模板的显式特化也在命名空间作用域声明.
template <>
// 在命名空间作用域将 Reader::accepts<void> 的显式特化定义为删除函数.
bool Reader::accepts<void>(void*) const = delete;
template <class T>
auto allowed(int) -> decltype(readable(std::declval<T*>()), std::true_type{});
template <class>
std::false_type allowed(...);
int main() {
    int value = 3;
    static_assert(decltype(allowed<int>(0))::value, "ordinary object");
    static_assert(!decltype(allowed<void>(0))::value, "void deleted");
    static_assert(!decltype(allowed<const void>(0))::value, "const void deleted");
    static_assert(!decltype(allowed<char>(0))::value, "char deleted");
    static_assert(!decltype(allowed<const char>(0))::value, "const char deleted");
    Reader reader;
    // T 推导为 int
    assert(readable(&value));
    assert(reader.accepts(&value));
}
