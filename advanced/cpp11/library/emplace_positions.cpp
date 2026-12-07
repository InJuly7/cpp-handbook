/* demo-meta
{
  "id": "advanced.library.emplace_positions",
  "learned": false,
  "title": "序列容器的置入位置接口",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "emplace_positions"
  ],
  "knowledge_points": [
    "emplace_back 直接转发元素构造实参",
    "emplace 接收插入位置",
    "deque 支持两端置入",
    "forward_list 使用 emplace_after"
  ],
  "prerequisites": [
    "advanced.object_model.perfect_forwarding",
    "basic.14_containers.vector",
    "advanced.type_system.auto_deduction"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/vector/emplace_back.html"
  ]
}
*/

#include <cassert>
#include <deque>
#include <forward_list>
#include <string>
#include <vector>

int main() {
    std::vector<std::string> values;
    // 将数量和字符作为构造实参转发, 直接构造尾部 string.
    // 调用 values.emplace_back, 用 3 和 'x' 在尾部直接构造 string 元素.
    values.emplace_back(3, 'x');
    auto first = values.emplace(values.begin(), 2, 'y');
    assert(*first == "yy" && values[1] == "xxx");
    std::deque<std::string> ends;
    ends.emplace_front("front");
    ends.emplace_back("back");
    assert(ends.front() == "front" && ends.back() == "back");
    std::forward_list<std::string> chain;
    // 单向链表在指定位置之后置入; before_begin() 用来定位首元素之前.
    // 用 4 和 'a' 在 chain.before_begin() 之后直接构造元素, 返回迭代器 item.
    auto item = chain.emplace_after(chain.before_begin(), 4, 'a');
    assert(*item == "aaaa" && chain.front() == "aaaa");
}
