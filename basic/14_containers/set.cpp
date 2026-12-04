/* demo-meta
{
  "id": "basic.14_containers.set",
  "learned": false,
  "title": "set 去重与排序",
  "standard": "c++98",
  "section": "14_containers",
  "kind": "library",
  "tags": [
    "containers",
    "set"
  ],
  "prerequisites": [
    "basic.10_templates.class_template",
    "basic.16_utilities.pair"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/set.html"
  ],
  "knowledge_points": [
    "有序唯一键",
    "insert 返回迭代器与成功标志",
    "find 与 count",
    "按键删除"
  ]
}
*/

#include <cassert>
#include <set>
#include <utility>

int main() {
    // 定义键类型为 int 的 set 有序唯一键集合 values.
    std::set<int> values;
    values.insert(3);
    values.insert(1);
    // 重复键保留原元素, insert 返回已有位置和 false.
    std::pair<std::set<int>::iterator, bool> result = values.insert(3);
    assert(!result.second && values.size() == 2);
    // set 按键排序, begin() 指向最小的键.
    assert(*values.begin() == 1);
    assert(values.find(3) != values.end());
    std::set<int>::size_type erased = values.erase(3);
    assert(erased == 1 && values.count(3) == 0);
}
