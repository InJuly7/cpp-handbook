/* demo-meta
{
  "id": "basic.17_streams.stream_state",
  "title": "流失败状态与恢复",
  "standard": "c++98",
  "section": "17_streams",
  "kind": "library",
  "tags": [
    "streams",
    "stream_state"
  ],
  "prerequisites": [
    "basic.13_strings.string_operations"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/io/ios_base/iostate.html"
  ]
}
*/

#include <cassert>
#include <sstream>
#include <string>

int main() {
    std::istringstream input("word 7");
    int value = 0;
    input >> value;
    assert(input.fail());
    input.clear();
    std::string skipped;
    input >> skipped >> value;
    assert(!input.fail() && skipped == "word" && value == 7);
}
