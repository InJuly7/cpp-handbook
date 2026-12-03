/* demo-meta
{
  "id": "advanced.library.unique_ptr",
  "title": "unique_ptr 独占资源",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "unique_ptr"
  ],
  "knowledge_points": [
    "独占所有权",
    " std::move 转移所有权",
    " reset 释放并替换资源",
    " release 移交原始指针"
  ],
  "prerequisites": [
    "advanced.object_model.move_semantics",
    "basic.08_lifetime.raii"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/unique_ptr.html"
  ]
}
*/

#include <cassert>
#include <memory>
#include <utility>

int main() {
    std::unique_ptr<int> owner(new int(3));
    std::unique_ptr<int> next(std::move(owner));
    assert(!owner && *next == 3);
    next.reset(new int(7));
    assert(*next == 7);
    int* raw = next.release();
    assert(!next && *raw == 7);
    delete raw;
}
