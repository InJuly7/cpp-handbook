/* demo-meta
{
  "id": "basic.19_library_topics.time_format",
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
    std::tm date = std::tm();
    date.tm_year = 124;
    date.tm_mon = 0;
    date.tm_mday = 2;
    char text[32] = {0};
    std::size_t length = std::strftime(text, sizeof(text), "%Y-%m-%d", &date);
    assert(length == 10);
    assert(std::string(text) == "2024-01-02");
}
