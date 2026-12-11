/* demo-meta
{
  "id": "advanced.object_model.implicit_move_generation",
  "learned": false,
  "title": "隐式移动生成与析构声明",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "implicit_move_generation"
  ],
  "knowledge_points": [
    "无特殊成员声明时生成移动",
    "用户声明析构函数抑制隐式移动",
    "default 显式恢复成员移动",
    "声明移动构造抑制另一个移动和拷贝操作"
  ],
  "prerequisites": [
    "advanced.object_model.defaulted_functions",
    "advanced.library.unique_ptr",
    "advanced.metaprogramming.type_traits"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/move_constructor.html"
  ]
}
*/

#include <cassert>
#include <memory>
#include <type_traits>
#include <utility>

struct Implicit {
    // Implicit 没有自己声明拷贝构造, 移动构造或析构函数, 编译器会生成移动构造
    // unique_ptr 不允许拷贝构造和拷贝赋值, 即隐式声明的拷贝构造与拷贝赋值定义为删除.
    std::unique_ptr<int> value{new int(4)};
};
struct Suppressed {
    std::unique_ptr<int> value;
    // 即使析构声明为 default, 编译器不会隐式声明移动构造.
    ~Suppressed() = default;
};
struct Restored {
    std::unique_ptr<int> value{new int(8)};
    Restored() = default;
    ~Restored() = default;
    // 显式 default 重新请求移动构造和移动赋值, 让 unique_ptr 成员转移所有权.
    // 显式默认化移动构造函数和移动赋值运算符.
    Restored(Restored&&) = default;
    Restored& operator=(Restored&&) = default;
};
struct OneMove {
    // 声明默认构造和移动构造
    OneMove() = default;
    OneMove(OneMove&&) = default;
};
int main() {
    // 规则:
    // 用户声明普通带参构造函数后, 编译器不再隐式声明默认构造函数; 其他特殊成员仍按各自规则声明.
    // 用户声明拷贝构造, 拷贝赋值或析构函数中的任意一个, 都会抑制隐式移动构造和移动赋值.
    // 用户声明任一移动操作会抑制另一项隐式移动操作, 并使隐式声明的拷贝构造和拷贝赋值被定义为删除.
    // 六个特殊成员函数
    // 默认构造 T()
    // 拷贝构造 T(const T& other)
    // 移动构造 T(T&& other)
    // 拷贝赋值 T& operator=(const T& other)
    // 移动赋值 T& operator=(T&& other)
    // 析构 ~T()

    // 检查能否用 Implicit 的右值构造 Implicit, 如下方用 std::move(first) 构造 second.
    // Implicit 未声明拷贝操作, 移动操作或析构函数, 编译器会隐式声明移动构造.
    static_assert(std::is_move_constructible<Implicit>::value, "implicit move");
    // unique_ptr 成员不可拷贝, Implicit 的隐式拷贝构造被定义为删除.
    static_assert(!std::is_copy_constructible<Implicit>::value, "unique ownership");
    // Suppressed 声明了析构函数, 因此不会有隐式移动构造. unique_ptr 成员也不可拷贝.
    static_assert(!std::is_move_constructible<Suppressed>::value, "destructor suppresses move");
    // OneMove 声明了移动构造, 隐式拷贝构造被定义为删除.
    static_assert(!std::is_copy_constructible<OneMove>::value, "move deletes implicit copy");
    // OneMove 不会有隐式移动赋值, 下方的拷贝赋值也不可用.
    static_assert(!std::is_move_assignable<OneMove>::value, "other move not generated");
    // OneMove 声明了移动构造, 隐式拷贝赋值被定义为删除.
    static_assert(!std::is_copy_assignable<OneMove>::value, "move deletes implicit copy assignment");

    Implicit first;
    Implicit second(std::move(first));
    Restored source;
    Restored target(std::move(source));
    assert(!first.value && *second.value == 4);
    assert(!source.value && *target.value == 8);
}
