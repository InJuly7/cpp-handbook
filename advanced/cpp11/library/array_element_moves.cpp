/* demo-meta
{
  "id": "advanced.library.array_element_moves",
  "learned": true,
  "title": "array 逐元素转移所有权",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "array_element_moves"
  ],
  "knowledge_points": [
    "array 的移动分别构造各个元素",
    "unique_ptr 元素移动后为空",
    "vector 的移动接管动态存储",
    "移动后的 vector 仍可查询和清空, 具体大小未指定"
  ],
  "prerequisites": [
    "advanced.library.std_array",
    "advanced.library.unique_ptr",
    "advanced.object_model.move_semantics",
    "advanced.type_system.auto_deduction"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/array.html",
    "https://en.cppreference.com/w/cpp/utility/move.html"
  ]
}
*/

#include <cassert>
#include <array>
#include <memory>
#include <utility>
#include <vector>

int main() {
    std::array<std::unique_ptr<int>, 2> source;
    source[0].reset(new int(3));
    source[1].reset(new int(7));
    // array 内部直接存放两个 unique_ptr. 构造 moved 时, 分别移动构造下标 0 和 1 的元素.
    // source 的两个指针都变为空, 整数 3 和 7 分别由 moved[0] 和 moved[1] 管理.
    auto moved = std::move(source);
    assert(!source[0] && !source[1] && *moved[0] == 3 && *moved[1] == 7);

    std::vector<std::unique_ptr<int>> dynamic;
    dynamic.emplace_back(new int(9));
    // 这里用 std::move(dynamic) 构造 owned, 由 owned 接管 vector 的动态存储.
    auto owned = std::move(dynamic);
    // 移动后的 dynamic 仍然有效, 具体大小未指定.
    // 调用 clear() 后, 可以确定 dynamic 为空.
    // owned 仍然持有原来的整数 9.
    dynamic.clear();
    assert(dynamic.empty());
    assert(owned.size() == 1 && *owned[0] == 9);
}
