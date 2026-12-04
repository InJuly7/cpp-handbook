/* demo-meta
{
  "id": "basic.19_library_topics.strtol",
  "learned": false,
  "title": "strtol 转换与结束位置",
  "standard": "c++98",
  "section": "19_library_topics",
  "kind": "library",
  "tags": [
    "library_topics",
    "strtol"
  ],
  "prerequisites": [
    "basic.05_arrays.c_string",
    "basic.06_pointers.pointer_to_pointer"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/string/byte/strtol.html"
  ],
  "knowledge_points": [
    "十进制字符串转 long",
    "end 定位未转换部分",
    "errno 检查",
    "无转换时的返回值"
  ]
}
*/

#include <cassert>
#include <cstdlib>
#include <cerrno>

int main() {
    const char text[] = "123rest";
    char* end = 0;
    errno = 0;
    // 基数 10 指定十进制; end 接收首个未转换字符的位置.
    long value = std::strtol(text, &end, 10);
    assert(errno == 0 && value == 123);
    assert(end == text + 3 && *end == 'r');
    const char invalid[] = "none";
    value = std::strtol(invalid, &end, 10);
    // 无数字可转换时 end 等于起点, 可与成功转换得到的 0 区分.
    assert(value == 0 && end == invalid);
}
