/* demo-meta
{
  "id": "advanced.object_model.shared_incomplete_type",
  "learned": true,
  "title": "共享指针成员与不完整类型",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "shared_incomplete_type"
  ],
  "knowledge_points": [
    "shared_ptr 可在所指类型不完整时声明特殊成员",
    "创建资源时提供完整类型",
    "默认拷贝共享实现对象",
    "默认移动转移共享指针"
  ],
  "prerequisites": [
    "advanced.library.shared_ptr",
    "basic.12_organization.declaration_definition"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/shared_ptr.html"
  ]
}
*/

#include <cassert>
#include <memory>
#include <utility>

struct Implementation;
class SharedState {
    // 声明共享指针成员 impl_, 模板实参 Implementation 此处仅声明未定义.
    std::shared_ptr<Implementation> impl_;

   public:
    explicit SharedState(int value);
    // 此处 Implementation 仍是不完整类型, 隐式特殊成员可管理 shared_ptr.
    int value() const;
    void set(int value);
};
struct Implementation {
    int value;
    explicit Implementation(int n) : value(n) {}
};
SharedState::SharedState(int value) : impl_(std::make_shared<Implementation>(value)) {}
int SharedState::value() const { return impl_ ? impl_->value : 0; }
void SharedState::set(int value) { impl_->value = value; }
int main() {
    // 调用带参构造函数
    SharedState first(3);
    // 默认拷贝共享同一个实现对象, first 与 copy 共享同一个 Implementation
    // copy.set 会改变 first 观察到的状态.
    SharedState copy(first);
    copy.set(7);
    assert(first.value() == 7);
    // first 与 moved 共享同一个 Implementation.
    SharedState moved(std::move(copy));
    assert(copy.value() == 0);
    assert(moved.value() == 7 && first.value() == 7);
}
