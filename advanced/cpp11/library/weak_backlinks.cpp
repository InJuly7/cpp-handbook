/* demo-meta
{
  "id": "advanced.library.weak_backlinks",
  "learned": true,
  "title": "弱反向链接打破所有权环",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "weak_backlinks"
  ],
  "knowledge_points": [
    "向下的 shared_ptr 持有节点",
    "向上的 weak_ptr 仅观察父节点",
    "父节点释放后子节点仍可被其他拥有者保留",
    "每个节点最终正常析构"
  ],
  "prerequisites": [
    "advanced.library.weak_lock"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/memory/weak_ptr.html"
  ]
}
*/

#include <cassert>
#include <memory>

struct Node {
    int& deleted;
    std::shared_ptr<Node> child;
    // child 持有子节点, parent 只观察父节点. 这样父子节点不会互相持有对方.
    std::weak_ptr<Node> parent;
    explicit Node(int& count) : deleted(count) {}
    ~Node() { ++deleted; }
};
int main() {
    int deleted = 0;
    auto root = std::make_shared<Node>(deleted);
    std::weak_ptr<Node> root_observer = root;
    root->child = std::make_shared<Node>(deleted);
    root->child->parent = root;
    std::weak_ptr<Node> child_observer = root->child;
    assert(root_observer.use_count() == 1 && child_observer.use_count() == 1);
    // 复制子节点的 shared_ptr, 即使父节点销毁, retained_child 也能让子节点存活.
    auto retained_child = root->child;
    assert(root_observer.use_count() == 1 && child_observer.use_count() == 2);
    // 成员 parent 是弱指针. lock() 返回的局部变量 parent 是临时持有父节点的共享指针.
    auto parent = retained_child->parent.lock();
    assert(parent == root);
    assert(root_observer.use_count() == 2 && child_observer.use_count() == 2);
    // 智能指针的析构, 不一定导致它所管理的对象析构.
    parent.reset();
    assert(root_observer.use_count() == 1 && child_observer.use_count() == 2);
    // 此时只剩 root 持有父节点. root.reset() 后父节点强引用计数为 0, 父节点析构, 且析构了父节点的 child 成员对象(智能指针析构), 但没有析构子节点对象
    // 自动析构成员对象 parent(弱指针), 自动析构成员对象 child(共享指针)
    // 子节点里的弱指针(指向的父节点已经销毁)随之过期.
    root.reset();
    assert(root_observer.use_count() == 0 && retained_child->parent.use_count() == 0 && child_observer.use_count() == 1);
    assert(deleted == 1 && retained_child->parent.expired());
    // 现在才释放子节点, 两次析构都给同一个 deleted 加 1.
    retained_child.reset();
    assert(root_observer.use_count() == 0 && child_observer.use_count() == 0);
    assert(deleted == 2);
}
