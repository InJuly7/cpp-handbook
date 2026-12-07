/* demo-meta
{
  "id": "advanced.library.emplace_immovable",
  "learned": false,
  "title": "直接构造不可移动元素与键值部分",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "emplace_immovable"
  ],
  "knowledge_points": [
    "节点容器可原位构造不可移动对象",
    "piecewise_construct 分别构造 pair 的两部分",
    "emplace 返回是否插入成功",
    "重复键结果不依赖临时构造次数"
  ],
  "prerequisites": [
    "advanced.object_model.deleted_functions",
    "advanced.library.std_tuple",
    "advanced.library.emplace_positions"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/map/emplace.html"
  ]
}
*/

#include <cassert>
#include <list>
#include <map>
#include <tuple>
#include <utility>

struct Item {
    int value;
    explicit Item(int n) : value(n) {}
    Item(const Item&) = delete;
    Item(Item&&) = delete;
};
int main() {
    std::list<Item> sequence;
    // 直接在容器节点中用 7 构造 Item, 无需复制或移动已有 Item.
    sequence.emplace_back(7);
    assert(sequence.front().value == 7);
    std::map<int, Item> values;
    // piecewise_construct 配合两个参数 tuple, 分别直接构造键和值.
    // 向 values.emplace 传入 std::piecewise_construct 和两组 tuple, 分别用 3 构造键, 用 9 构造值.
    auto inserted = values.emplace(std::piecewise_construct, std::forward_as_tuple(3), std::forward_as_tuple(9));
    auto duplicate = values.emplace(std::piecewise_construct, std::forward_as_tuple(3), std::forward_as_tuple(11));
    assert(inserted.second && !duplicate.second && values.size() == 1);
    assert(duplicate.first->second.value == 9);
}
