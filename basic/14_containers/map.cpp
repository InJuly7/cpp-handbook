/* demo-meta
{
  "id": "basic.14_containers.map",
  "title": "map 键值映射",
  "standard": "c++98",
  "section": "14_containers",
  "kind": "library",
  "tags": [
    "containers",
    "map"
  ],
  "prerequisites": [
    "basic.10_templates.class_template"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/container/map.html"
  ]
}
*/

#include <cassert>
#include <map>
#include <string>

int main() {
    std::map<std::string, int> counts;
    counts["cat"] = 2;
    counts["cat"] += 1;
    assert(counts.find("cat")->second == 3);
    assert(counts.find("dog") == counts.end());
    assert(counts.size() == 1);
    int initial = counts["dog"];
    // operator[] 为缺失键插入值初始化的 int.
    assert(initial == 0 && counts.size() == 2);
}
