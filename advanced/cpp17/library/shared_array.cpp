/* demo-meta
{
  "id": "advanced.library.shared_array",
  "learned": true,
  "title": "C++17 的共享数组所有权",
  "standard": "c++17",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "shared_array"
  ],
  "knowledge_points": [
    "shared_ptr<T[]> 从 C++17 起提供数组支持",
    "operator[] 访问数组元素",
    "拷贝共享同一数组",
    "最后一个拥有者执行数组销毁"
  ],
  "prerequisites": [
    "advanced.library.shared_ptr",
    "advanced.library.unique_array_ownership"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/shared_ptr.html"
  ]
}
*/

#include <cassert>
#include <memory>

struct Item {
    static int alive;
    int value = 0;
    Item() { ++alive; }
    ~Item() { --alive; }
};
int Item::alive = 0;
int main() {
    // 用 std::shared_ptr<Item[]> 对象 owner 管理 new Item[2] 创建的数组.
    // use_count() 统计整个数组的拥有者数量, Item::alive 统计存活的元素数量.
    std::shared_ptr<Item[]> owner(new Item[2]);
    assert(owner.use_count() == 1 && Item::alive == 2);
    owner[1].value = 9;

    // 拷贝 owner 后, owner 和 copy 共享同一个数组, 两者读到的是同一份计数.
    auto copy = owner;
    assert(owner.use_count() == 2 && copy.use_count() == 2);
    assert(Item::alive == 2);

    // owner 变空, 只剩 copy 持有数组, 两个元素仍然存活.
    owner.reset();
    assert(owner.use_count() == 0 && copy.use_count() == 1);
    assert(Item::alive == 2 && copy[1].value == 9);

    // 最后一个拥有者 copy 释放所有权, delete[] 销毁两个元素并释放数组存储.
    copy.reset();
    assert(copy.use_count() == 0 && Item::alive == 0);
    // make_shared<T[]> 的数组重载从 C++20 起提供.
}
