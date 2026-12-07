/* demo-meta
{
  "id": "basic.19_library_topics.time_format",
  "learned": true,
  "title": "格式化固定日期",
  "standard": "c++03",
  "section": "19_library_topics",
  "kind": "library",
  "tags": [
    "library_topics",
    "time_format"
  ],
  "prerequisites": [
    "basic.07_classes.struct",
    "basic.18_language_topics.value_initialization",
    "basic.05_arrays.c_string"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/chrono/c/strftime.html"
  ],
  "knowledge_points": [
    "tm 日期字段约定",
    "固定日期初始化",
    "strftime 格式字符串",
    "写入长度"
  ]
}
*/

#include <cassert>
#include <ctime>
#include <string>

int main() {
    // 定义 std::tm 日期时间对象 date, 用 std::tm() 值初始化表达式初始化它.
    std::tm date = std::tm();
    // tm_year 从 1900 起计年, tm_mon 从 0 起计月, 这里表示 2026-12-07.
    date.tm_year = 126;
    date.tm_mon = 11;
    date.tm_mday = 7;
    char text[32] = {0};
    // strftime 按格式写入日期文本, 返回长度排除末尾零字符.
    std::size_t length = std::strftime(text, sizeof(text), "%Y-%m-%d", &date);
    assert(length == 10);
    assert(std::string(text) == "2026-12-07");
}
