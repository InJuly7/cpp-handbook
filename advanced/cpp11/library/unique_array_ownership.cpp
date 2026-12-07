/* demo-meta
{
  "id": "advanced.library.unique_array_ownership",
  "learned": false,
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
    "移动后源数组指针为空",
    "作用域结束析构每个元素"
  ],
  "prerequisites": [
    "advanced.library.unique_ptr",
    "basic.08_lifetime.destructor",
    "advanced.type_system.auto_deduction"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/unique_ptr.html"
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
        // 数组特化提供下标访问, 并在释放时使用 delete[] 析构全部元素.
        // 定义管理 Item 动态数组的 std::unique_ptr<Item[]> 对象 items.
        std::unique_ptr<Item[]> items(new Item[3]);
        items[1].value = 7;
        auto moved = std::move(items);
        assert(!items && moved[1].value == 7 && Item::alive == 3);
    }
    assert(Item::alive == 0);
}
