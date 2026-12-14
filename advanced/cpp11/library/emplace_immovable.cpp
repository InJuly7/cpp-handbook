/* demo-meta
{
  "id": "advanced.library.emplace_immovable",
  "learned": true,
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
    // emplace_back 添加新元素到容器尾
    // 把 7 传给 Item(int), 直接在链表节点里构造元素, 无需拷贝或移动 Item.
    sequence.emplace_back(7);
    assert(sequence.front().value == 7);

    std::map<int, Item> values;
    // map 的元素是 pair<const int, Item>.
    // piecewise_construct 让 pair 的两个成员分别接收构造实参.
    // 第一个 forward_as_tuple 把 3 传给键, 第二个把 9 传给 Item(int).
    // emplace 返回 pair<iterator, bool>.
    // first 指向新插入的元素, 如果键已存在, 则指向已有元素.
    // second 表示是否插入成功.
    auto inserted = values.emplace(std::piecewise_construct, std::forward_as_tuple(3), std::forward_as_tuple(9));
    assert(inserted.second && values.size() == 1);
    // 键 3 已存在, 这次插入失败. 只检查插入结果, 不假定是否构造过临时元素.
    auto duplicate = values.emplace(std::piecewise_construct, std::forward_as_tuple(3), std::forward_as_tuple(11));
    assert(!duplicate.second && values.size() == 1);
    // duplicate.first 指向键 3 的原有元素, 它的 second 是 Item, 其中的 value 仍为 9.
    assert(duplicate.first->first == 3 && duplicate.first->second.value == 9);
}
