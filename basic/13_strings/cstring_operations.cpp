/* demo-meta
{
  "id": "basic.13_strings.cstring_operations",
  "learned": false,
  "title": "C 字符串复制与连接",
  "standard": "c++98",
  "section": "13_strings",
  "kind": "library",
  "tags": [
    "strings",
    "cstring_operations"
  ],
  "prerequisites": [
    "basic.05_arrays.c_string",
    "basic.06_pointers.pointer_arithmetic"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/string/byte.html"
  ],
  "knowledge_points": [
    "strcat 拼接",
    "strcpy 复制",
    "strcmp 比较",
    "strchr 定位",
    "缓冲区容量"
  ]
}
*/

#include <cassert>
#include <cstring>

int main() {
    char buffer[16] = "cat";
    // 调用 std::strcat, 将字符串 "s" 拼接到 buffer 中的字符串尾部.
    // strcat 在末尾追加, strcpy 从开头复制; 两者都要求目标容量充足.
    std::strcat(buffer, "s");
    assert(std::strcmp(buffer, "cats") == 0);
    char copy[16];
    std::strcpy(copy, buffer);
    assert(std::strlen(copy) == 4);
    // strchr 返回首个匹配字符的地址.
    assert(std::strchr(copy, 't') == copy + 2);
    // 目标数组为终止符和全部字符预留空间.
}
