/* demo-meta
{
  "id": "advanced.library.string_conversions",
  "learned": false,
  "title": "字符串与数值转换",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "string_conversions"
  ],
  "knowledge_points": [
    "to_string 创建十进制字符串",
    " stoi 解析前缀并报告位置",
    " 非法输入的异常"
  ],
  "prerequisites": [
    "basic.13_strings.string_operations",
    "basic.11_exceptions.throw_catch"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/string/basic_string/stol.html"
  ]
}
*/

#include <cassert>
#include <string>
#include <stdexcept>

int main() {
    // 调用 std::to_string(42), 用返回的十进制字符串初始化 text.
    std::string text = std::to_string(42);
    assert(text == "42");
    std::size_t used = 0;
    // stoi 解析合法数字前缀, 通过 used 报告已消费的字符数.
    // 调用 std::stoi, 传入待解析字符串和输出位置 used 的地址, 用转换结果初始化 value.
    int value = std::stoi("123tail", &used);
    assert(value == 123 && used == 3);
    bool caught = false;
    try {
        std::stoi("none");
    } catch (const std::invalid_argument&) {
        caught = true;
    }
    assert(caught);
}
