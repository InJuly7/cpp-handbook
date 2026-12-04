/* demo-meta
{
  "id": "advanced.library.weak_from_this",
  "learned": false,
  "title": "weak_from_this 与共享所有权前置条件",
  "standard": "c++17",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "weak_from_this"
  ],
  "knowledge_points": [
    "C++17 的 weak_from_this 返回弱引用",
    "未建立共享所有权时弱引用为空",
    "共享工厂创建后可安全锁定",
    "C++17 的 shared_from_this 失败抛出 bad_weak_ptr"
  ],
  "prerequisites": [
    "advanced.library.shared_from_this"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/enable_shared_from_this.html"
  ]
}
*/

#include <cassert>
#include <memory>

struct Node : std::enable_shared_from_this<Node> {};
int main() {
    Node local;
    // 尚未建立共享所有权时, weak_from_this 给出空弱引用, shared_from_this 则抛出异常.
    assert(local.weak_from_this().expired());
    bool caught = false;
    try {
        auto invalid = local.shared_from_this();
        (void)invalid;
    } catch (const std::bad_weak_ptr&) {
        caught = true;
    }
    assert(caught);
    auto owner = std::make_shared<Node>();
    auto weak = owner->weak_from_this();
    auto retained = weak.lock();
    assert(retained && !owner.owner_before(retained) && !retained.owner_before(owner));
    owner.reset();
    retained.reset();
    assert(weak.expired());
}
