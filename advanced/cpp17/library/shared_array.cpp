/* demo-meta
{
  "id": "advanced.library.shared_array",
  "learned": false,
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
    // shared_ptr 的数组特化支持下标和数组销毁, 拷贝后共享同一组元素.
    std::shared_ptr<Item[]> owner(new Item[2]);
    owner[1].value = 9;
    auto copy = owner;
    owner.reset();
    assert(Item::alive == 2 && copy[1].value == 9);
    copy.reset();
    assert(Item::alive == 0);
    // make_shared<T[]> 的数组重载从 C++20 起提供.
}
