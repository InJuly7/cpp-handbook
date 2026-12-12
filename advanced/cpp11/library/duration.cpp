/* demo-meta
{
  "id": "advanced.library.duration",
  "learned": true,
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
    // duration 的周期决定计数单位. count() 只返回这个单位下的计数.
    // whole 的单位是秒, 计数为 2. fraction 的单位是毫秒, 计数为 1500.
    seconds whole(2);
    milliseconds fraction(1500);

    // duration_cast<milliseconds>(whole) 把 2 秒换算成 2000 毫秒.
    // 两段时长相加得到 total, 计数为 2000 + 1500 = 3500.
    milliseconds total = duration_cast<milliseconds>(whole) + fraction;
    assert(total.count() == 3500);

    // 转成整数秒时, 3500 毫秒只保留 3 整秒, 剩下的 500 毫秒被截去.
    seconds truncated = duration_cast<seconds>(total);
    assert(truncated.count() == 3);
}
