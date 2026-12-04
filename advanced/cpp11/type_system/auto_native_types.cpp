/* demo-meta
{
  "id": "advanced.type_system.auto_native_types",
  "learned": false,
  "title": "auto 保留容器和闭包的实际类型",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "auto_native_types"
  ],
  "knowledge_points": [
    "size 结果保留容器 size_type",
    "auto& 遍历保持 const 键类型",
    "auto 直接保存闭包类型",
    "显式 pair 转换形成独立副本"
  ],
  "prerequisites": [
    "advanced.type_system.auto_deduction",
    "advanced.library.unordered_containers"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/auto.html"
  ]
}
*/

#include <cassert>
#include <functional>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>

int main() {
    std::vector<int> values{2, 4, 6};
    auto count = values.size();
    static_assert(std::is_same<decltype(count), std::vector<int>::size_type>::value, "size type");
    std::unordered_map<std::string, int> scores{{"red", 2}};
    // auto& 保留容器元素真实的 pair<const string, int>& 类型, 直接修改映射值.
    for (auto& entry : scores) {
        static_assert(std::is_same<decltype(entry), std::pair<const std::string, int>&>::value, "native element");
        entry.second += 3;
    }
    std::pair<std::string, int> converted = *scores.begin();
    converted.second = 99;
    auto offset = [count](int value) { return value + static_cast<int>(count); };
    std::function<int(int)> wrapped = offset;
    assert(scores.at("red") == 5 && converted.second == 99);
    assert(offset(2) == 5 && wrapped(2) == 5);
}
