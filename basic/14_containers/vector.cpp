/* demo-meta
{
  "id": "basic.14_containers.vector",
  "learned": true,
  "title": "vector 动态数组",
  "standard": "c++98",
  "section": "14_containers",
  "kind": "library",
  "tags": [
    "containers",
    "vector"
  ],
  "prerequisites": [
    "basic.10_templates.class_template"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/vector.html"
  ],
  "knowledge_points": [
    "push_back 与 pop_back",
    "size 与下标访问",
    "front 与 back",
    "insert 与 erase"
  ]
}
*/

#include <cassert>
#include <vector>

int main() {
    // 定义元素类型为 int 的 vector 动态数组 values, 对它进行默认初始化.
    std::vector<int> values; // values 为 {}.
    // push_back 在尾部追加, pop_back 移除尾部元素.
    values.push_back(2); // values 为 {2}.
    values.push_back(4); // values 为 {2, 4}.
    values.push_back(6); // values 为 {2, 4, 6}.
    assert(values.size() == 3 && values[1] == 4);
    values.pop_back(); // values 为 {2, 4}.
    assert(values.back() == 4);
    // insert 在指定位置之前插入, erase 移除指定位置的元素.
    values.insert(values.begin(), 1); // values 为 {1, 2, 4}.
    assert(values.front() == 1 && values.size() == 3);
    values.erase(values.begin()); // values 为 {2, 4}.
    assert(values.front() == 2);
}
