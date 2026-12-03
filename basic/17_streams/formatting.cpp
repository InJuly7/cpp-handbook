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
    "basic.13_strings.string_operations"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/io/manip.html"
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
