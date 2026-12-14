/* demo-meta
{
  "id": "advanced.library.emplace_positions",
  "learned": true,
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
    // emplace_back 把 3 和 'x' 传给 string 的构造函数, 在末尾构造出 "xxx".
    values.emplace_back(3, 'x');
    // emplace 的第一个实参指定位置, 后两个实参构造 "yy". 插入后 first 指向开头的 "yy".
    auto first = values.emplace(values.begin(), 2, 'y');
    assert(*first == "yy" && values[1] == "xxx");

    // deque 可以在两端直接构造元素. 先在队首放入 "front", 再在队尾放入 "back".
    std::deque<std::string> ends;
    ends.emplace_front("front");
    ends.emplace_back("back");
    assert(ends.front() == "front" && ends.back() == "back");

    std::forward_list<std::string> chain;
    // before_begin() 返回指向首元素之前位置的迭代器.
    // emplace_after 在该位置之后构造 "aaaa", 使其成为首元素.
    // 用返回的指向新元素的迭代器初始化 item.
    auto item = chain.emplace_after(chain.before_begin(), 4, 'a');
    assert(*item == "aaaa" && chain.front() == "aaaa");
}
