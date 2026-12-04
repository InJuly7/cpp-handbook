/* demo-meta
{
  "id": "basic.17_streams.formatting",
  "learned": false,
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
    // 固定 locale, 让十进制小数点等格式保持可预测.
    output.imbue(std::locale::classic());
    output << std::hex << 255 << ' ';
    // 向 output 插入 dec, setfill 和 setw 操纵符, 再插入整数 7.
    // setw(3) 只设下一项宽度; setfill 设置补位字符.
    output << std::dec << std::setfill('0') << std::setw(3) << 7;
    // fixed 下的精度 2 表示保留两位小数.
    output << ' ' << std::fixed << std::setprecision(2) << 1.5;
    assert(output.str() == "ff 007 1.50");
}
