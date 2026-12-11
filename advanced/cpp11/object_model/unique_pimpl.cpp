/* demo-meta
{
  "id": "advanced.object_model.unique_pimpl",
  "learned": true,
  "title": "在完整实现类型之后定义特殊成员",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "unique_pimpl"
  ],
  "knowledge_points": [
    "unique_ptr 成员可指向前置声明类型",
    "实现类型完整后定义析构和移动",
    "拷贝操作显式深拷贝实现对象",
    "移动后的对象可重新赋值使用"
  ],
  "prerequisites": [
    "advanced.library.unique_ptr",
    "advanced.object_model.rule_of_five"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/pimpl.html"
  ]
}
*/

#include <cassert>
#include <memory>
#include <utility>
#include <vector>

// 接口区域.
class Ledger {
    struct Impl;
    // 声明独占指针成员 impl_, 所指的嵌套类型 Impl 此时只有前置声明.
    std::unique_ptr<Impl> impl_;

   public:
    explicit Ledger(int value);
    ~Ledger();
    Ledger(Ledger&&) noexcept;
    Ledger& operator=(Ledger&&) noexcept;
    Ledger(const Ledger&);
    Ledger& operator=(const Ledger&);
    int value() const;
    void set(int value);
};
// 实现区域, 在同一 CPP 中保持定义顺序.
struct Ledger::Impl {
    std::vector<int> values;
    // 构造含一个元素的 values, 元素初值为 value.
    explicit Impl(int value) : values(1, value) {}
};
Ledger::Ledger(int value) : impl_(new Impl(value)) {}
// 在 Impl 完整后定义析构和移动操作, 让 unique_ptr 的删除路径见到完整类型.
Ledger::~Ledger() = default;
Ledger::Ledger(Ledger&&) noexcept = default;
Ledger& Ledger::operator=(Ledger&&) noexcept = default;
Ledger::Ledger(const Ledger& other) : impl_(other.impl_ ? new Impl(*other.impl_) : nullptr) {}
Ledger& Ledger::operator=(const Ledger& other) {
    Ledger copy(other);
    impl_.swap(copy.impl_);
    return *this;
}
int Ledger::value() const { return impl_ ? impl_->values[0] : 0; }
void Ledger::set(int value) {
    if (impl_) {
        impl_->values[0] = value;
    } else {
        impl_.reset(new Impl(value));
    }
}
int main() {
    Ledger original(3);
    Ledger copy(original);
    copy.set(7);
    assert(original.value() == 3 && copy.value() == 7);
    Ledger assigned(0);
    assigned = copy;
    copy.set(9);
    assert(assigned.value() == 7);
    Ledger moved(std::move(original));
    // 移交所有权后 original.impl_ 为空, original.set(11) 执行 else 分支并重新创建实现对象.
    original.set(11);
    assert(moved.value() == 3 && original.value() == 11);
    assigned = std::move(moved);
    assert(assigned.value() == 3);
}
