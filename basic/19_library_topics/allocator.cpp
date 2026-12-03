/* demo-meta
{
  "id": "basic.19_library_topics.allocator",
  "title": "allocator 分离分配与构造",
  "standard": "c++98",
  "section": "19_library_topics",
  "kind": "library",
  "tags": [
    "library_topics",
    "allocator"
  ],
  "prerequisites": [
    "basic.06_pointers.address_dereference"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/allocator.html"
  ]
}
*/

#include <cassert>
#include <memory>

int main() {
    std::allocator<int> allocator;
    int* storage = allocator.allocate(1);
    allocator.construct(storage, 7);
    assert(*storage == 7);
    allocator.destroy(storage);
    allocator.deallocate(storage, 1);
}
