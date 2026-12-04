/* demo-meta
{
  "id": "basic.17_streams.stream_state",
  "learned": false,
  "title": "流失败状态与恢复",
  "standard": "c++98",
  "section": "17_streams",
  "kind": "library",
  "tags": [
    "streams",
    "stream_state"
  ],
  "prerequisites": [
    "basic.17_streams.string_stream"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/io/ios_base/iostate.html"
  ],
  "knowledge_points": [
    "提取失败与 fail()",
    "clear() 重置状态",
    "重新读取原输入",
    "连续提取"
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
    // 调用 input.clear(), 清除流状态标志.
    // clear 重置错误标志后才能继续提取, 原来的 word 仍留在输入序列中.
    input.clear();
    std::string skipped;
    input >> skipped >> value;
    assert(!input.fail() && skipped == "word" && value == 7);
}
