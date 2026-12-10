/* demo-meta
{
  "id": "advanced.library.unique_ptr",
  "learned": true,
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
    // 定义独占所有权智能指针 owner, 管理由 new int(3) 创建的对象.
    // 只有一个所有者, 所有权可以转交 std::move
    std::unique_ptr<int> owner(new int(3));
    // 移动转交独占所有权, 原 unique_ptr 变为空.
    std::unique_ptr<int> next(std::move(owner));
    assert(!owner && *next == 3);
    // reset 先接管新指针并释放原资源;
    next.reset(new int(7));
    assert(*next == 7);
    // release 交出指针但保留资源供调用者接管
    // 调用 next.release(), 用交出的原始指针初始化 raw.
    int* raw = next.release();
    assert(!next && *raw == 7);
    delete raw;
}
