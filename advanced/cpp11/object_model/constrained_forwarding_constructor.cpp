/* demo-meta
{
  "id": "advanced.object_model.constrained_forwarding_constructor",
  "learned": true,
  "title": "约束转发构造函数的候选范围",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "constrained_forwarding_constructor"
  ],
  "knowledge_points": [
    "decay 移除 cv 和引用, 将字符串字面量的类型退化为指针",
    "is_base_of 排除自身和派生对象",
    "用 Router 验证实际选中的拷贝和移动构造函数",
    "整数实参交给索引重载",
    "U 的默认类型替换决定转发构造函数能否成为候选",
    "enable_if 的第二个模板实参指定条件成立时的类型",
    "is_constructible 约束可构造字符串的类型"
  ],
  "prerequisites": [
    "advanced.metaprogramming.enable_if",
    "advanced.object_model.forwarding_constructor_priority",
    "advanced.object_model.perfect_forwarding",
    "advanced.library.string_conversions"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/types/decay.html",
    "https://en.cppreference.com/w/cpp/types/is_base_of.html",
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
   public:
    enum class Router { text, index, copy, move };

   private:
    std::string name_;
    bool from_text_ = false;
    Router router_;

   public:
    template <class T,
              class U = typename std::enable_if<!std::is_base_of<Named, typename std::decay<T>::type>::value &&
                                                !std::is_integral<typename std::remove_reference<T>::type>::value &&
                                                std::is_constructible<std::string, T&&>::value,
                                                bool>::type>
    // 条件 1: 取 T 退化后的类型, 排除 Named 自身及其派生类.
    // 条件 2: 去掉 T 的引用后, 检查所得类型是否为非整数类型.
    // 条件 3: 检查能否用 T&& 直接构造 std::string, 保留实参的值类别.
    // 三个条件都成立时, 取 enable_if 的第二个模板实参 bool 作为 U 的默认类型.
    // 任一条件失败时, enable_if 没有 type, U 的默认类型替换失败 (SFINAE).
    // 转发构造函数模板被排除, 编译器继续考虑其他构造函数.
    // 只让兼容字符串的实参进入转发构造; 自身, 派生类和整数交给对应普通构造.
    // 定义接收 T&& 的 Named 构造函数模板, 用 std::enable_if 约束此构造函数模板.
    explicit Named(T&& text) : name_(std::forward<T>(text)), router_(Router::text) {
        // 此时 U 是 bool, 用 U{true} 将来源标记从 false 改为 true.
        from_text_ = U{true};
    }
    explicit Named(int index) : name_(std::to_string(index)), router_(Router::index) {}
    Named(const Named& other)
        : name_(other.name_), from_text_(other.from_text_), router_(Router::copy) {}
    Named(Named&& other) noexcept(std::is_nothrow_move_constructible<std::string>::value)
        : name_(std::move(other.name_)), from_text_(other.from_text_), router_(Router::move) {}

    const std::string& name() const { return name_; }
    bool from_text() const { return from_text_; }
    Router router() const { return router_; }
};

struct Derived : Named {
    Derived() : Named("leaf") {}
    Derived(const Derived& other) : Named(other) {}
    Derived(Derived&& other) : Named(std::move(other)) {}
};
int main() {
    // "root" 和 "leaf" 都使转发模板推导出 T = const char (&)[5].
    static_assert(std::is_same<std::decay<const char (&)[5]>::type, const char*>::value, "string literal decays to const char pointer");
    // "root" 满足三个条件, U = bool, 转发构造函数将来源标为文本.
    Named original("root");
    assert(original.name() == "root");
    assert(original.from_text());
    assert(original.router() == Named::Router::text);

    // 对 original, 转发模板推导出 T = Named&. 退化后, 同类判断返回 true.
    // 转发模板被排除, 拷贝构造函数复制 original 的 name_ 和 from_text_.
    static_assert(std::is_same<std::decay<Named&>::type, Named>::value, "decay of Named& is Named");
    static_assert(std::is_base_of<Named, Named>::value, "same class counts");
    Named copy(original);
    assert(copy.name() == "root");
    assert(copy.from_text());
    assert(copy.router() == Named::Router::copy);

    // 对 index, 转发模板推导出 T = short&.
    short index = 3;
    static_assert(std::is_same<std::decay<short&>::type, short>::value, "decay of short& is short");
    // short 使条件 2 为 false, 转发模板被排除, 此处选中 Named(int).
    Named indexed(index);
    assert(indexed.name() == "3");
    assert(!indexed.from_text());
    assert(indexed.router() == Named::Router::index);

    // 派生类拷贝时, Named(other) 使转发模板推导出 T = const Derived&.
    static_assert(std::is_same<std::decay<const Derived&>::type, Derived>::value, "decay of const Derived& is Derived");
    static_assert(!std::is_base_of<Named, const Derived&>::value, "a reference is not a class");
    static_assert(std::is_base_of<Named, std::decay<const Derived&>::type>::value, "Named is a base of Derived");
    // 调用基类的转发构造函数, U = bool.
    Derived source;
    assert(source.name() == "leaf" && source.from_text() == true && source.router() == Named::Router::text);
    // 左值 source 选择 Derived 的拷贝构造. Named(other) 排除转发模板后选择基类拷贝构造.
    Derived derived_copy(source);
    assert(derived_copy.name() == "leaf");
    assert(derived_copy.router() == Named::Router::copy);

    // 派生类移动时, Named(std::move(other)) 推导出 T = Derived, 形参才是 Derived&&.
    static_assert(std::is_same<std::decay<Derived>::type, Derived>::value, "decay of Derived is Derived");
    // std::move(source) 选择 Derived 的移动构造. 基类的转发模板被排除后选择基类移动构造.
    Derived derived_move(std::move(source));
    assert(derived_move.name() == "leaf");
    assert(derived_move.router() == Named::Router::move);

    // 检查不兼容的字符串指针时, T = const char16_t*.
    static_assert(std::is_same<std::decay<const char16_t*>::type, const char16_t*>::value, "decay keeps the pointee const");
    // 条件 3 为 false, 无法为 U 得到默认类型, 此调用也没有其他可用构造函数.
    static_assert(!std::is_constructible<Named, const char16_t*>::value, "reject incompatible text");
}
