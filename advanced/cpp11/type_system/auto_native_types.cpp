/* demo-meta
{
  "id": "advanced.type_system.auto_native_types",
  "learned": true,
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
    "advanced.library.unordered_containers",
    "advanced.type_system.range_for",
    "advanced.library.std_function",
    "advanced.metaprogramming.is_same"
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
    // 用 values.size() 的返回类型 std::vector<int>::size_type 推导 count 的类型.
    auto count = values.size();
    static_assert(std::is_same<decltype(count), std::vector<int>::size_type>::value, "size type");
    // 用 Lambda 表达式初始化 offset, 由 auto 推导其闭包类型.
    auto offset = [count](int value) { return value + static_cast<int>(count); };
    std::function<int(int)> wrapped = offset;
    assert(offset(2) == 5 && wrapped(2) == 5);

    std::unordered_map<std::string, int> scores{{"red", 2}};
    // auto& 保留容器元素真实的 pair<const string, int>& 类型, 直接修改映射值.
    // 用 auto& 定义 entry, 每轮绑定到 scores 的一个实际元素.
    for (auto& entry : scores) {
        static_assert(std::is_same<decltype(entry), std::pair<const std::string, int>&>::value, "native element");
        entry.second += 3;
    }
    std::pair<std::string, int> converted = *scores.begin();
    converted.second = 99;
    // value = unordered_map.at(key)
    assert(scores.at("red") == 5 && converted.second == 99);
}
