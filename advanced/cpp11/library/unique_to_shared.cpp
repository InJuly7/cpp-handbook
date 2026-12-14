/* demo-meta
{
  "id": "advanced.library.unique_to_shared",
  "learned": true,
  "title": "从独占所有权升级为共享所有权",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "unique_to_shared"
  ],
  "knowledge_points": [
    "shared_ptr 从 unique_ptr 接管资源",
    "源独占指针变为空",
    "自定义删除器保留到最后一个共享拥有者",
    "拷贝共享指针保留同一所有权组"
  ],
  "prerequisites": [
    "advanced.library.unique_custom_deleters",
    "advanced.library.shared_ptr",
    "advanced.type_system.auto_deduction"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/shared_ptr.html"
  ]
}
*/

#include <cassert>
#include <memory>
#include <utility>

struct Cleanup {
    int* deleted;
    void operator()(int* value) const noexcept {
        ++*deleted;
        delete value;
    }
};
int main() {
    int deleted = 0;
    std::unique_ptr<int, Cleanup> exclusive(new int(6), Cleanup{&deleted});
    // 用 std::move(exclusive) 构造 shared, 由 shared 接管指针和删除器 Cleanup, exclusive 变为空.
    std::shared_ptr<int> shared(std::move(exclusive));
    // 拷贝 shared 得到 other. 两者共同管理同一个整数 6, 共享拥有者从 1 个变成 2 个.
    auto other = shared;
    assert(!exclusive && shared.use_count() == 2 && *other == 6);

    // shared 放弃所有权后还剩 other, 此时不会调用删除器.
    shared.reset();
    assert(deleted == 0 && other.use_count() == 1);
    // other 也放弃所有权, 最后一个拥有者消失, Cleanup 把 deleted 加 1 并释放整数.
    other.reset();
    assert(deleted == 1);
}
