/* demo-meta
{
  "id": "basic.14_containers.priority_queue",
  "learned": true,
  "title": "priority_queue 大根堆与小根堆",
  "standard": "c++98",
  "section": "14_containers",
  "kind": "library",
  "tags": [
    "containers",
    "priority_queue"
  ],
  "prerequisites": [
    "basic.14_containers.queue",
    "basic.02_operators.comparison"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/priority_queue.html"
  ],
  "knowledge_points": [
    "按优先级取出",
    "默认最大值优先",
    "区间构造自动建立大根堆",
    "greater 比较规则建立小根堆",
    "top 查询",
    "pop 后更新最大值"
  ]
}
*/

#include <cassert>
#include <functional>
#include <queue>
#include <vector>

int main() {
    // 定义元素类型为 int 的 priority_queue 优先队列适配器 values.
    // priority_queue 默认用 vector 保存元素, 自动按大根堆规则管理.
    // 大根堆中父节点的值不小于子节点, 堆顶最大, 不要求所有元素整体有序.
    // 通过 push(), pop(), top() 存取元素, 不提供下标, 迭代器, front() 或 back().
    // 以下只列出包含的元素, 不表示内部存储顺序.
    std::priority_queue<int> values;  // values 为空.
    // 每次 push 都自动调整堆, 不需要手动连接节点或另行建堆.
    values.push(2);  // values 包含 {2}, top() 为 2.
    values.push(7);  // values 包含 {2, 7}, top() 为 7.
    values.push(3);  // values 包含 {2, 3, 7}, top() 为 7.
    // 默认比较规则让最大值位于 top(), pop 后下一个最大值成为顶部.
    assert(values.top() == 7);
    values.pop();  // values 包含 {2, 3}, top() 为 3.
    assert(values.top() == 3);

    // 定义 int 数组 data, 用一组已有数据一次性建立大根堆.
    int data[] = {2, 7, 3, 5, 1};
    // data + 5 指向数组末尾之后, [data, data + 5) 包含全部 5 个元素.
    // 定义优先队列 max_heap, 区间构造函数复制这些元素并自动建立大根堆.
    std::priority_queue<int> max_heap(data, data + 5);
    // max_heap 包含 {1, 2, 3, 5, 7}, top() 为 7; 不表示内部存储顺序.
    assert(max_heap.size() == 5 && max_heap.top() == 7);
    max_heap.pop();  // max_heap 包含 {1, 2, 3, 5}, top() 为 5.
    assert(max_heap.size() == 4 && max_heap.top() == 5);
    max_heap.push(9);  // max_heap 包含 {1, 2, 3, 5, 9}, top() 为 9.
    assert(max_heap.size() == 5 && max_heap.top() == 9);

    // 定义小根堆 min_heap, 元素类型为 int, 底层容器为 vector<int>. 默认 less<int> 让最大值优先, 改用 greater<int> 让最小值优先.
    // 小根堆中父节点的值不大于子节点; C++98 的嵌套模板结束符两个'>' 之间要有空格.
    std::priority_queue<int, std::vector<int>, std::greater<int> > min_heap(data, data + 5);
    // min_heap 包含 {1, 2, 3, 5, 7}, top() 为 1; 不表示内部存储顺序.
    assert(min_heap.size() == 5 && min_heap.top() == 1);
    min_heap.pop();  // min_heap 包含 {2, 3, 5, 7}, top() 为 2.
    assert(min_heap.size() == 4 && min_heap.top() == 2);
    min_heap.push(0);  // min_heap 包含 {0, 2, 3, 5, 7}, top() 为 0.
    assert(min_heap.size() == 5 && min_heap.top() == 0);
}
