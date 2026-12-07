/* demo-meta
{
  "id": "advanced.object_model.constrained_forwarding_constructor",
  "learned": false,
  "title": "约束转发构造函数的候选范围",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "constrained_forwarding_constructor"
  ],
  "knowledge_points": [
    "decay 移除 cv 和引用供分类",
    "is_base_of 排除自身和派生对象",
    "整数实参交给索引重载",
    "is_constructible 约束可构造字符串的类型"
  ],
  "prerequisites": [
    "advanced.metaprogramming.enable_if",
    "advanced.object_model.forwarding_constructor_priority",
    "advanced.object_model.perfect_forwarding",
    "advanced.library.string_conversions"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/types/enable_if.html",
    "https://en.cppreference.com/w/cpp/types/is_constructible.html"
  ]
}
*/

#include <cassert>
#include <string>
#include <type_traits>
#include <utility>

class Named {
    std::string name_;

   public:
    template <class T,
              class = typename std::enable_if<!std::is_base_of<Named, typename std::decay<T>::type>::value &&
                                              !std::is_integral<typename std::remove_reference<T>::type>::value &&
                                              std::is_constructible<std::string, T&&>::value>::type>
    // 只让兼容字符串的实参进入转发构造; 自身, 派生类和整数交给对应普通构造.
    // 定义接收 T&& 的 Named 构造函数模板, 用 std::enable_if 约束此构造函数模板.
    explicit Named(T&& text) : name_(std::forward<T>(text)) {}
    explicit Named(int index) : name_(std::to_string(index)) {}
    const std::string& name() const { return name_; }
};
struct Derived : Named {
    Derived() : Named("leaf") {}
    Derived(const Derived& other) : Named(other) {}
    Derived(Derived&& other) : Named(std::move(other)) {}
};
int main() {
    Named original("root");
    Named copy(original);
    short index = 3;
    Named indexed(index);
    Derived source;
    Derived derived_copy(source);
    Derived derived_move(std::move(source));
    static_assert(!std::is_constructible<Named, const char16_t*>::value, "reject incompatible text");
    assert(copy.name() == "root" && indexed.name() == "3");
    assert(derived_copy.name() == "leaf" && derived_move.name() == "leaf");
}
