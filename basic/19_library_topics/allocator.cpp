/* demo-meta
{
  "id": "basic.19_library_topics.allocator",
  "learned": true,
  "title": "allocator 分离分配与构造",
  "standard": "c++98",
  "section": "19_library_topics",
  "kind": "library",
  "tags": [
    "library_topics",
    "allocator"
  ],
  "prerequisites": [
    "basic.08_lifetime.new_delete",
    "basic.08_lifetime.destructor"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/allocator.html"
  ],
  "knowledge_points": [
    "allocate 分配原始存储",
    "construct 构造对象",
    "destroy 析构",
    "deallocate 释放存储",
    "逐个构造和销毁多个元素",
    "复制构造类对象并验证析构"
  ]
}
*/

#include <cassert>
#include <memory>

class Item {
    int& _number;

   public:
    explicit Item(int& number) : _number(number) {}
    ~Item() { --_number; }
    int get() { return _number; }
};

int main() {
    // 定义 int 类型的标准分配器 allocator, 对它进行默认初始化.
    std::allocator<int> allocator;
    // allocate 仅取得原始存储, construct 随后在其中构造对象.
    int* storage = allocator.allocate(1);
    allocator.construct(storage, 7);
    assert(*storage == 7);
    // 先结束对象生存期. 对类对象执行 destroy 会调用析构函数.
    allocator.destroy(storage);
    // 用 deallocate 释放对应存储.
    allocator.deallocate(storage, 1);

    // 一次分配三个元素的空间, 再用各自的地址逐个构造.
    int* array = allocator.allocate(3);
    allocator.construct(array, 1);
    allocator.construct(array + 1, 2);
    allocator.construct(array + 2, 3);
    assert(array[0] == 1 && array[1] == 2 && array[2] == 3);
    for (int i = 0; i < 3; i++) {
        allocator.destroy(array + i);
    }
    allocator.deallocate(array, 3);

    std::allocator<Item> allocator_class;
    Item* item = allocator_class.allocate(1);
    int number = 10;
    Item initial(number);
    // 复制构造 Item, 两个对象的引用成员都绑定到 number.
    allocator_class.construct(item, initial);
    assert(item->get() == number && item->get() == 10);
    allocator_class.destroy(item);
    // item 已销毁, 通过仍存活的 number 和 initial 验证析构效果.
    assert(number == 9 && initial.get() == 9);
    allocator_class.deallocate(item, 1);
}
