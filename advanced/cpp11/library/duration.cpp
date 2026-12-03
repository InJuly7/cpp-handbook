/* demo-meta
{
  "id": "advanced.library.duration",
  "title": "chrono 时长与单位转换",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "duration"
  ],
  "knowledge_points": [
    "duration 的计数与周期",
    " duration_cast 转换单位",
    " 时长加法",
    " 整数单位转换截断"
  ],
  "prerequisites": [
    "basic.02_operators.conversions"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/chrono/duration.html"
  ]
}
*/

#include <cassert>
#include <chrono>

int main() {
    using namespace std::chrono;
    seconds whole(2);
    milliseconds fraction(1500);
    milliseconds total = duration_cast<milliseconds>(whole) + fraction;
    assert(total.count() == 3500);
    seconds truncated = duration_cast<seconds>(total);
    assert(truncated.count() == 3);
}
