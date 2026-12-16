/* demo-meta
{
  "id": "advanced.library.chrono_literals",
  "learned": false,
  "title": "标准时长字面量与单位转换",
  "standard": "c++14",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "chrono_literals"
  ],
  "knowledge_points": [
    "chrono_literals 提供小时秒和毫秒后缀",
    "不同单位时长可相加",
    "duration_cast 显式选择结果单位",
    "编译期核对时长计算"
  ],
  "prerequisites": [
    "advanced.library.duration",
    "advanced.constant_evaluation.user_literals"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/chrono/duration.html"
  ]
}
*/

#include <cassert>
#include <chrono>

int main() {
    // 引入 std::chrono_literals 中的时长后缀. h 表示小时, s 表示秒, ms 表示毫秒.
    using namespace std::chrono_literals;
    // 1h + 30s 得到 3630 秒, 再加 250ms, 结果以毫秒计.
    constexpr auto delay = 1h + 30s + 250ms;
    // duration_cast 显式指定毫秒为单位, 这里计数仍为 3630250.
    constexpr auto milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(delay);
    static_assert(milliseconds.count() == 3630250, "duration calculation");
    assert(500ms + 500ms == 1s);
}
