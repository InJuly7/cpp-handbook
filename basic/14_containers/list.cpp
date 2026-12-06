/* demo-meta
{
  "id": "basic.14_containers.list",
  "learned": true,
  "title": "list 节点转移",
  "standard": "c++98",
  "section": "14_containers",
  "kind": "library",
  "tags": [
    "containers",
    "list"
  ],
  "prerequisites": [
    "basic.14_containers.vector",
    "basic.06_pointers.address_dereference"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/list.html"
  ],
  "knowledge_points": [
    "list 迭代器",
    "节点间移动",
    "splice 转移节点",
    "转移后的源容器"
  ]
}
*/

#include <cassert>
#include <list>

int main() {
    // 定义元素类型为 int 的 list 双向链表 first.
    // 不支持operator[]访问
    std::list<int> first; // first 为 {}.
    first.push_back(1); // first 为 {1}.
    first.push_back(3); // first 为 {1, 3}.
    std::list<int> second(1, 2); // second 为 {2}.
    // 定义 list<int>::iterator 类型的迭代器 position, 用 first.begin() 初始化它.
    std::list<int>::iterator position = first.begin();
    ++position;
    // 把 second 的节点转移到 position 之前, 元素留在原节点中.
    first.splice(position, second); // first 为 {1, 2, 3}, second 为 {}.
    assert(second.empty() && first.size() == 3);
    position = first.begin();
    ++position;
    assert(*position == 2);
    --position;
    assert(*position == 1);
    /*
     * 错误用法, 不执行:
     * list 不提供 operator[], 不能用下标访问元素.
     * GCC 14 诊断示例:
     * no match for 'operator[]' (operand types are 'std::__cxx11::list<int>' and 'int')
     * assert(first[0] == 1);
     */
}
