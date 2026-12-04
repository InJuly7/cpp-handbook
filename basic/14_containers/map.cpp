/* demo-meta
{
  "id": "basic.14_containers.map",
  "learned": false,
  "title": "map 键值映射",
  "standard": "c++98",
  "section": "14_containers",
  "kind": "library",
  "tags": [
    "containers",
    "map"
  ],
  "prerequisites": [
    "basic.10_templates.class_template",
    "basic.13_strings.string_operations"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/map.html"
  ],
  "knowledge_points": [
    "键值映射",
    "operator[] 访问与插入",
    "缺失键的初始值",
    "find 查询"
  ]
}
*/

#include <cassert>
#include <map>
#include <string>

int main() {
    // 定义 map 关联容器 counts, 键类型为 std::string, 映射值类型为 int.
    std::map<std::string, int> counts;
    counts["cat"] = 2;
    counts["cat"] += 1;
    assert(counts.find("cat")->second == 3);
    // find 查询缺失键时返回 end(), 容器内容保持原样.
    assert(counts.find("dog") == counts.end());
    assert(counts.size() == 1);
    int initial = counts["dog"];
    // operator[] 为缺失键插入值初始化的 int.
    assert(initial == 0 && counts.size() == 2);
}
