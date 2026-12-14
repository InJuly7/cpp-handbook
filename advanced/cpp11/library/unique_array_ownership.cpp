/* demo-meta
{
  "id": "advanced.library.unique_array_ownership",
  "learned": true,
  "title": "独占数组的访问与统一销毁",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "unique_array_ownership"
  ],
  "knowledge_points": [
    "unique_ptr<T[]> 选择数组删除形式",
    "下标访问数组元素",
    "移动构造转移数组所有权, 源指针变空, 元素仍存活",
    "所有者析构或调用 reset() 时销毁数组元素"
  ],
  "prerequisites": [
    "advanced.library.unique_ptr",
    "basic.08_lifetime.destructor",
    "advanced.type_system.auto_deduction"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/unique_ptr.html",
    "https://en.cppreference.com/w/cpp/memory/unique_ptr/unique_ptr.html",
    "https://en.cppreference.com/w/cpp/memory/unique_ptr/reset.html"
  ]
}
*/

#include <cassert>
#include <memory>
#include <utility>

struct Item {
    static int alive;
    int value = 0;
    Item() { ++alive; }
    ~Item() { --alive; }
};
int Item::alive = 0;
int main() {
    {
        // 定义 items, 用 unique_ptr 的数组特化管理 new Item[3] 创建的数组.
        std::unique_ptr<Item[]> items(new Item[3]);
        assert(Item::alive == 3);
        // 下标访问数组元素
        items[1].value = 7;

        // 移动构造转移数组所有权, 源指针变空, 元素仍存活
        // 用 std::move(items) 移动构造 moved. 只转移数组的所有权, 不析构数组元素.
        auto moved = std::move(items);
        assert(!items && moved[1].value == 7);
        assert(Item::alive == 3);
    }
    // 当 unique_ptr<Item[]> 析构时, 如果它保存的指针非空, 就调用默认删除器执行 delete[], 析构数组中的每个元素, 并释放数组内存.
    // moved 先析构, 用 delete[] 销毁 3 个元素并释放数组.
    // 之后 items 析构, 它已为空.
    assert(Item::alive == 0);

    std::unique_ptr<Item[]> more(new Item[2]);
    assert(Item::alive == 2);
    // 调用 more.reset() 立即销毁数组元素并释放数组. more 仍然存在, 但已为空.
    more.reset();
    assert(!more && Item::alive == 0);
}
