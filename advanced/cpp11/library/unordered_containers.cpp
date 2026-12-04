/* demo-meta
{
  "id": "advanced.library.unordered_containers",
  "learned": false,
  "title": "无序关联容器",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "unordered_containers"
  ],
  "knowledge_points": [
    "unordered_map 的键值访问",
    " unordered_set 去重",
    " find 与 count",
    " 按键验证结果"
  ],
  "prerequisites": [
    "basic.14_containers.map",
    "advanced.type_system.list_initialization"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/unordered_map.html"
  ]
}
*/

#include <cassert>
#include <unordered_map>
#include <unordered_set>
#include <string>

int main() {
    std::unordered_map<std::string, int> counts;
    counts["cat"] = 2;
    counts["dog"] = 3;
    assert(counts.find("cat")->second == 2);
    std::unordered_set<int> unique{3, 1, 3};
    assert(unique.size() == 2 && unique.count(3) == 1);
    // 验证键值, 容器的遍历次序由实现决定.
}
