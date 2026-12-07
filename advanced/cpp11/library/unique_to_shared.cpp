/* demo-meta
{
  "id": "advanced.library.unique_to_shared",
  "learned": false,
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
    // 从 unique_ptr 移动接管指针和删除器, 后续由最后一个共享拥有者触发清理.
    // 用 std::move(exclusive) 初始化 shared, 将独占所有权交给共享指针.
    std::shared_ptr<int> shared(std::move(exclusive));
    auto other = shared;
    assert(!exclusive && shared.use_count() == 2 && *other == 6);
    shared.reset();
    assert(deleted == 0 && other.use_count() == 1);
    other.reset();
    assert(deleted == 1);
}
