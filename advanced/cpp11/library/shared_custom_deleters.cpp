/* demo-meta
{
  "id": "advanced.library.shared_custom_deleters",
  "learned": false,
  "title": "共享指针隐藏删除器类型",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "shared_custom_deleters"
  ],
  "knowledge_points": [
    "不同删除器产生相同 shared_ptr 类型",
    "get_deleter 查询保存的删除器",
    "共享指针可统一存入容器",
    "最后一个拥有者调用各自的删除器"
  ],
  "prerequisites": [
    "advanced.library.shared_ptr",
    "advanced.lambdas.lambda_captures",
    "advanced.object_model.noexcept",
    "advanced.type_system.nullptr",
    "advanced.metaprogramming.is_same"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/shared_ptr.html"
  ]
}
*/

#include <cassert>
#include <memory>
#include <type_traits>
#include <vector>

int main() {
    int first_deleted = 0, second_deleted = 0;
    auto first_cleanup = [&first_deleted](int* p) noexcept {
        ++first_deleted;
        delete p;
    };
    auto second_cleanup = [&second_deleted](int* p) noexcept {
        ++second_deleted;
        delete p;
    };
    // shared_ptr 的模板类型只含元素类型, 删除器保存在共享状态中.
    // 用原始指针和 first_cleanup 初始化 first; 下方的 second 使用同一指针类型和另一删除器.
    std::shared_ptr<int> first(new int(3), first_cleanup);
    std::shared_ptr<int> second(new int(5), second_cleanup);
    static_assert(!std::is_same<decltype(first_cleanup), decltype(second_cleanup)>::value, "different closure types");
    static_assert(std::is_same<decltype(first), decltype(second)>::value, "same shared pointer type");
    // 用 std::get_deleter 按 first_cleanup 的闭包类型查询 first 保存的删除器.
    assert(std::get_deleter<decltype(first_cleanup)>(first) != nullptr);
    assert(std::get_deleter<decltype(second_cleanup)>(first) == nullptr);
    std::vector<std::shared_ptr<int>> owners{first, second};
    first.reset();
    second.reset();
    assert(first_deleted == 0 && second_deleted == 0);
    // 各共享状态在最后一个拥有者释放时调用自己的删除器.
    owners.clear();
    assert(first_deleted == 1 && second_deleted == 1);
}
