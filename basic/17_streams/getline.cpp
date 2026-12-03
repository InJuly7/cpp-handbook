/* demo-meta
{
  "id": "basic.17_streams.getline",
  "title": "getline 读取内存中的一行",
  "standard": "c++98",
  "section": "17_streams",
  "kind": "library",
  "tags": [
    "streams",
    "getline"
  ],
  "prerequisites": [
    "basic.17_streams.string_stream",
    "basic.17_streams.stream_state"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/string/basic_string/getline.html"
  ],
  "knowledge_points": [
    "getline 读取整行",
    "换行符作为分隔",
    "保留行内空格",
    "EOF 与失败状态"
  ]
}
*/

#include <cassert>
#include <sstream>
#include <string>

int main() {
    std::istringstream input("first line\nsecond line\n");
    std::string line;
    std::getline(input, line);
    assert(line == "first line");
    std::getline(input, line);
    assert(line == "second line");
    std::getline(input, line);
    assert(input.eof() && input.fail());
}
