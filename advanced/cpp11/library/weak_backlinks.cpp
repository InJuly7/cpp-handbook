/* demo-meta
{
  "id": "advanced.library.weak_backlinks",
  "learned": false,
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
    // 反向链接使用弱引用, 让父子关系形成树形所有权, 父节点可独立释放.
    // 声明观察父节点的弱指针 parent; 上方的 child 持有子节点的共享所有权.
    std::weak_ptr<Node> parent;
    explicit Node(int& count) : deleted(count) {}
    ~Node() { ++deleted; }
};
int main() {
    int deleted = 0;
    auto root = std::make_shared<Node>(deleted);
    root->child = std::make_shared<Node>(deleted);
    root->child->parent = root;
    auto retained_child = root->child;
    auto parent = retained_child->parent.lock();
    assert(parent == root);
    parent.reset();
    root.reset();
    assert(deleted == 1 && retained_child->parent.expired());
    retained_child.reset();
    assert(deleted == 2);
}
