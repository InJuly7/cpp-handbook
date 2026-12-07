/* demo-meta
{
  "id": "advanced.library.regex_emplacement",
  "learned": false,
  "title": "置入函数调用 explicit 构造函数",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "regex_emplacement"
  ],
  "knowledge_points": [
    "emplace_back 直接初始化容器元素",
    "push_back 需要元素类型或允许的隐式转换",
    "regex 的字符串构造函数为 explicit",
    "运行时提供满足前置条件的有效字符串"
  ],
  "prerequisites": [
    "advanced.type_system.list_initialization",
    "advanced.metaprogramming.type_traits",
    "advanced.library.emplace_positions",
    "advanced.object_model.explicit_conversion",
    "advanced.type_system.nullptr"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/regex/basic_regex/basic_regex.html"
  ]
}
*/

#include <cassert>
#include <regex>
#include <type_traits>
#include <vector>

int main() {
    static_assert(std::is_constructible<std::regex, const char*>::value, "direct initialization");
    static_assert(!std::is_convertible<const char*, std::regex>::value, "explicit constructor");
    std::vector<std::regex> patterns;
    // emplace_back 直接初始化 regex, 可调用 explicit 的字符串构造函数.
    // 调用 patterns.emplace_back, 用 "[a-z]+" 直接构造 std::regex 元素.
    patterns.emplace_back("[a-z]+");
    // push_back 接收 regex, 因而这里先显式构造再传入.
    patterns.push_back(std::regex("[0-9]+"));
    bool word = std::regex_match("oak", patterns[0]);
    bool number = std::regex_match("123", patterns[1]);
    assert(word && number && !std::regex_match("123", patterns[0]));
    /*
     * 错误用法, 不执行:
     * 空指针不满足有效字符序列的前置条件, 执行此构造会产生未定义行为.
     * 此代码可以编译, 没有标准要求的编译报错.
     * patterns.emplace_back(nullptr);
     */
}
