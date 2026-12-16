/* demo-meta
{
  "id": "advanced.object_model.rule_of_five",
  "learned": true,
  "title": "资源类的五个特殊成员函数",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "rule_of_five"
  ],
  "knowledge_points": [
    "显式配套析构和拷贝操作",
    "深拷贝保持独立资源",
    "默认移动转移 unique_ptr",
    "noexcept 移动接口",
    "拷贝赋值先深拷贝构造临时对象再移动赋值"
  ],
  "prerequisites": [
    "basic.08_lifetime.rule_of_three",
    "advanced.library.unique_ptr",
    "advanced.object_model.defaulted_functions",
    "advanced.object_model.noexcept",
    "advanced.type_system.nullptr"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/rule_of_three.html"
  ]
}
*/

#include <cassert>
#include <memory>
#include <utility>

class Box {
    std::unique_ptr<int> value_;

   public:
    explicit Box(int value) : value_(new int(value)) {}
    ~Box() = default;
    Box(const Box& other) : value_(other.value_ ? new int(*other.value_) : nullptr) {}
    // 返回类实例的引用
    Box& operator=(const Box& other) {
        // 用 other 深拷贝构造 copy. 若构造抛出, 目标对象保持原值.
        // 将 std::move(copy.value_) 移动赋值给 value_, 接管新资源并释放旧资源.
        // 也可交换两个指针, 让 copy 在析构时释放旧资源.
        Box copy(other);
        // value_.swap(copy.value_);
        value_ = std::move(copy.value_);
        return *this;
    }
    // 将 Box 的移动构造和移动赋值显式默认化, 并声明为 noexcept.
    Box(Box&&) noexcept = default;
    Box& operator=(Box&&) noexcept = default;
    bool empty() const { return !value_; }
    int value() const { return value_ ? *value_ : 0; }
    void set(int value) { value_.reset(new int(value)); }
};
int main() {
    Box original(3);
    Box copy(original);
    copy.set(7);
    assert(original.value() == 3 && copy.value() == 7);
    Box assigned(0);
    // 将左值 copy 绑定到 const Box& 形参 other, 调用 assigned 的拷贝赋值运算符.
    assigned = copy;
    copy.set(9);
    assert(assigned.value() == 7 && copy.value() == 9);
    // 将亡值表达式 std::move(original) 绑定到 Box&& 形参, 调用移动构造函数初始化 moved.
    Box moved(std::move(original));
    assert(moved.value() == 3 && original.empty());
    // 将亡值表达式 std::move(copy) 绑定到 Box&& 形参, 调用 assigned 的移动赋值运算符.
    assigned = std::move(copy);
    assert(assigned.value() == 9 && copy.empty());
}
