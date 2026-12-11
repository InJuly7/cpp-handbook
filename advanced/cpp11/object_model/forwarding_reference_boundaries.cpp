/* demo-meta
{
  "id": "advanced.object_model.forwarding_reference_boundaries",
  "learned": true,
  "title": "转发引用的推导与语法边界",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "forwarding_reference_boundaries"
  ],
  "knowledge_points": [
    "推导的 T&& 可接收左值和右值",
    "const T&& 是普通右值引用",
    "vector<T>&& 具有固定的外层类型",
    "类模板的 T&& 形参类型已确定"
  ],
  "prerequisites": [
    "advanced.object_model.forwarding_references",
    "advanced.metaprogramming.type_traits",
    "advanced.object_model.move_semantics",
    "advanced.object_model.perfect_forwarding",
    "advanced.object_model.reference_collapsing"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/reference.html"
  ]
}
*/

#include <cassert>
#include <type_traits>
#include <utility>
#include <vector>

template <class T>
bool accepts_lvalue(T&&) {
    return std::is_lvalue_reference<T>::value;
}
template <class T>
// const_rvalue 接收 const T 的右值引用; 下方 vector_rvalue 接收 std::vector<T> 的右值引用.
int const_rvalue(const T&& value) {
    return value;
}
template <class T>
std::size_t vector_rvalue(std::vector<T>&& values) {
    return values.size();
}
template <class T>
struct Sink {
    T value{};
    // T 已由 Sink<int> 确定, 这里是普通 int&&; set 的 U 则在调用时重新推导.
    // 这里并不是转发引用推导
    void push(T&& item) { value = std::move(item); }
    template <class U>
    void set(U&& item) {
        // std::forward<U>(item) 保留实参的值类别, 参与赋值运算符的重载选择.
        value = std::forward<U>(item);
    }
};
int main() {
    int number = 4;
    const int fixed = 6;
    assert(accepts_lvalue(number) && accepts_lvalue(fixed));
    assert(!accepts_lvalue(8));
    assert(const_rvalue(9) == 9);
    // 调用 initializer_list 列表构造函数
    // std::vector<int>(1,2) 调用(size, value) 构造函数
    assert(vector_rvalue(std::vector<int>{1, 2}) == 2);
    Sink<int> sink;
    assert(sink.value == 0);
    static_assert(std::is_same<decltype(&Sink<int>::push), void (Sink<int>::*)(int&&)>::value, "class type already fixed");
    sink.set(number);
    assert(sink.value == 4);
    sink.push(7);
    assert(sink.value == 7);
    /*
     * 错误用法, 不执行:
     * Sink<int> 的 push 形参已固定为 int&&, 不能绑定左值 number.
     * GCC 14 诊断示例:
     * cannot bind rvalue reference of type 'int&&' to lvalue of type 'int'
     * sink.push(number);
     */
    /*
     * 错误用法, 不执行:
     * const T&& 是普通右值引用, 不能绑定左值 number, 不使用转发引用推导.
     * GCC 14 诊断示例:
     * cannot bind rvalue reference of type 'const int&&' to lvalue of type 'int'
     * const_rvalue(number);
     */
}
