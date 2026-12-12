/* demo-meta
{
  "id": "advanced.object_model.destructor_exception_specification",
  "learned": true,
  "title": "析构函数的默认异常说明",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "destructor_exception_specification"
  ],
  "knowledge_points": [
    "普通析构函数默认不抛出异常",
    "成员析构的异常说明影响隐式析构",
    "基类析构的异常说明传播到派生类",
    "is_nothrow_destructible 查询接口保证"
  ],
  "prerequisites": [
    "advanced.object_model.noexcept",
    "advanced.metaprogramming.type_traits"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/destructor.html"
  ]
}
*/

#include <cassert>
#include <type_traits>

struct Plain {
    ~Plain() {}
};
struct Potential {
    // 定义 Potential 的析构函数, 用 noexcept(false) 指定其可以抛出异常.
    ~Potential() noexcept(false) {}
};
// 成员或基类具有可能抛出的析构接口时, 隐式析构的异常说明随之改变.
struct Member {
    Potential value;
};
struct Derived : Potential {};
int main() {
    // 一般的单继承情形: 基类成员初始化, 基类构造函数体, 派生类成员初始化, 派生类构造函数体.
    // 析构顺序: 派生类析构函数体, 派生类成员析构, 基类析构函数体, 基类成员析构.
    // 用 std::is_nothrow_destructible 查询 Plain 的析构是否保证不抛出异常.
    static_assert(std::is_nothrow_destructible<Plain>::value, "default guarantee");
    static_assert(!std::is_nothrow_destructible<Potential>::value, "potentially throwing interface");
    static_assert(!std::is_nothrow_destructible<Member>::value, "member propagation");
    static_assert(!std::is_nothrow_destructible<Derived>::value, "base propagation");
}
