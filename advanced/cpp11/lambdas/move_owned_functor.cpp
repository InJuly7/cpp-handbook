/* demo-meta
{
  "id": "advanced.lambdas.move_owned_functor",
  "learned": true,
  "title": "手写拥有独占资源的函数对象",
  "standard": "c++11",
  "section": "lambdas",
  "kind": "language",
  "tags": [
    "lambdas",
    "move_owned_functor"
  ],
  "knowledge_points": [
    "构造函数将资源移动到函数对象成员",
    "operator() 提供调用接口",
    "隐式移动转移函数对象的成员资源"
  ],
  "prerequisites": [
    "advanced.library.unique_ptr",
    "basic.15_algorithms.functor_transform",
    "advanced.object_model.implicit_move_generation"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/functional.html"
  ]
}
*/

#include <cassert>
#include <memory>
#include <utility>

class Read {
    std::unique_ptr<int> value_;

   public:
    // 形参 value 的类型是 std::unique_ptr<int>&&, 但表达式 value 是左值.
    // 用 std::move(value) 移动构造成员 value_, 让函数对象接管资源.
    explicit Read(std::unique_ptr<int>&& value) : value_(std::move(value)) {}

    // 返回 value_ 保存的指针, 只能通过它读取 int, 不转移所有权.
    const int* get() const { return value_.get(); }

    // 返回类型是 int, 函数名是 operator(), 后一对 () 表示形参列表为空.
    // 末尾的 const 表示这是一个 const 成员函数.
    int operator()() const { return *value_; }
};

int main() {
    std::unique_ptr<int> owner(new int(5));
    assert(owner.get() != nullptr);

    // 调用 Read(std::unique_ptr<int>&&) 直接(带参)初始化 read.
    // 实参表达式 std::move(owner) 的值类别是将亡值, 它仍指代 owner.
    // 右值引用形参 value 绑定到 owner, 此时所有权尚未转移.
    // 构造 read.value_ 时才转移所有权, 构造完成后 owner 为空.
    Read read(std::move(owner));
    assert(owner.get() == nullptr);
    assert(read.get() != nullptr);

    // 调用编译器隐式生成的移动构造函数 Read(Read&&) 直接初始化 moved.
    // moved.value_ 接管资源, read.value_ 变为空. 此时调用 read() 会解引用空指针.
    Read moved(std::move(read));
    assert(read.get() == nullptr);
    assert(moved.get() != nullptr);

    // moved() 等价于 moved.operator()(), 返回 *moved.value_ 的值 5.
    const int result = moved();
    assert(result == 5);

    /*
     * C++14 起可用 Lambda 初始化捕获实现相同的所有权转移. 以下代码仅作对照, 不参与编译.
     *
     * std::unique_ptr<int> owner(new int(5));
     *
     * auto read = [value = std::move(owner)]() {
     *     return *value;
     * };
     *
     * auto moved = std::move(read);
     * assert(moved() == 5);
     */
}
