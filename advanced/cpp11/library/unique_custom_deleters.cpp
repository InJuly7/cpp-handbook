/* demo-meta
{
  "id": "advanced.library.unique_custom_deleters",
  "learned": false,
  "title": "独占指针的删除器类型与异常清理",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "unique_custom_deleters"
  ],
  "knowledge_points": [
    "删除器类型是 unique_ptr 类型的一部分",
    "有状态删除器保存清理上下文",
    "异常离开作用域仍执行删除器",
    "函数指针也可作为删除器"
  ],
  "prerequisites": [
    "advanced.library.unique_ptr",
    "advanced.object_model.noexcept",
    "advanced.type_system.decltype",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/unique_ptr.html"
  ]
}
*/

#include <cassert>
#include <memory>
#include <stdexcept>
#include <type_traits>

struct CountDelete {
    int* count;
    void operator()(int* value) const noexcept {
        ++*count;
        delete value;
    }
};
void plain_delete(int* value) noexcept { delete value; }
int main() {
    int deleted = 0;
    bool caught = false;
    try {
        // 删除器类型写进 unique_ptr 类型中, 其状态随拥有者保存并用于析构清理.
        // 定义 owner, 用 CountDelete 指定删除器类型, 用 CountDelete{&deleted} 初始化保存的删除器.
        std::unique_ptr<int, CountDelete> owner(new int(7), CountDelete{&deleted});
        assert(*owner == 7);
        throw std::runtime_error("stop");
    } catch (const std::runtime_error&) {
        caught = true;
    }
    assert(caught && deleted == 1);
    std::unique_ptr<int, decltype(&plain_delete)> other(new int(9), plain_delete);
    static_assert(!std::is_same<decltype(other), std::unique_ptr<int, CountDelete>>::value, "deleter in type");
    assert(*other == 9);
}
