/* demo-meta
{
  "id": "advanced.library.shared_ptr",
  "learned": true,
  "title": "shared_ptr 共享所有权",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "shared_ptr"
  ],
  "knowledge_points": [
    "make_shared 构造共享对象",
    "拷贝共享同一资源",
    "单线程下查询 use_count",
    "reset 释放当前持有的所有权"
  ],
  "prerequisites": [
    "advanced.library.unique_ptr",
    "basic.08_lifetime.destructor"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/shared_ptr.html"
  ]
}
*/

#include <cassert>
#include <memory>

int main() {
    // 多个所有者可以一起让对象存活, 最后一个所有者放手时, 才能销毁对象
    // 调用 std::make_shared<int>(3), 用返回的共享所有权指针初始化 first.
    std::shared_ptr<int> first = std::make_shared<int>(3);
    assert(first.use_count() == 1);
    {
        // 拷贝后共享同一个对象; 最后一个强拥有者释放时才销毁该对象.
        std::shared_ptr<int> second = first;
        assert(first.use_count() == 2 && second.use_count() == 2);
        *second = 7;
        assert(*first == 7);
        first.reset();
        assert(!first && second.use_count() == 1 && *second == 7);
    }
    assert(!first);
}
