/* demo-meta
{
  "id": "basic.19_library_topics.allocator",
  "learned": false,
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
    "deallocate 释放存储"
  ]
}
*/

#include <cassert>
#include <memory>

int main() {
    // 定义 int 类型的标准分配器 allocator, 对它进行默认初始化.
    std::allocator<int> allocator;
    // allocate 仅取得原始存储, construct 随后在其中构造对象.
    int* storage = allocator.allocate(1);
    allocator.construct(storage, 7);
    assert(*storage == 7);
    // 先结束对象生存期, 再用 deallocate 释放对应存储.
    allocator.destroy(storage);
    allocator.deallocate(storage, 1);
}
