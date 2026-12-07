/* demo-meta
{
  "id": "advanced.object_model.rule_of_five",
  "learned": false,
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
    "拷贝赋值先构造后交换"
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
    Box& operator=(const Box& other) {
        // 先深拷贝出临时对象, 成功后交换资源; 若构造抛出, 原目标仍保持原值.
        Box copy(other);
        value_.swap(copy.value_);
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
    assigned = copy;
    copy.set(9);
    assert(assigned.value() == 7 && copy.value() == 9);
    Box moved(std::move(original));
    assert(moved.value() == 3 && original.empty());
    assigned = std::move(copy);
    assert(assigned.value() == 9 && copy.empty());
}
