/* demo-meta
{
  "id": "basic.17_streams.formatting",
  "title": "流格式控制",
  "standard": "c++98",
  "section": "17_streams",
  "kind": "library",
  "tags": [
    "streams",
    "formatting"
  ],
  "prerequisites": [
    "basic.17_streams.string_stream"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/io/manip.html"
  ],
  "knowledge_points": [
    "hex 与 dec 进制",
    "setfill 与 setw",
    "fixed 与 setprecision",
    "classic locale 固定格式"
  ]
}
*/

#include <cassert>
#include <sstream>
#include <iomanip>
#include <locale>

int main() {
    std::ostringstream output;
    output.imbue(std::locale::classic());
    output << std::hex << 255 << ' ';
    output << std::dec << std::setfill('0') << std::setw(3) << 7;
    output << ' ' << std::fixed << std::setprecision(2) << 1.5;
    assert(output.str() == "ff 007 1.50");
}
