/* demo-meta
{
  "id": "advanced.library.duration",
  "learned": false,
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
    // 定义整数秒时长 whole, 计数为 2; 下方的 fraction 以毫秒计数.
    seconds whole(2);
    milliseconds fraction(1500);
    // duration_cast 按单位换算计数; 转为整数秒时会截去不足一秒的部分.
    // 用 duration_cast<milliseconds> 将 whole 转为毫秒, 与 fraction 相加得到 total.
    milliseconds total = duration_cast<milliseconds>(whole) + fraction;
    assert(total.count() == 3500);
    seconds truncated = duration_cast<seconds>(total);
    assert(truncated.count() == 3);
}
