/* demo-meta
{
  "id": "advanced.lambdas.bind_evaluation_time",
  "learned": false,
  "title": "bind 实参保存与延迟求值",
  "standard": "c++11",
  "section": "lambdas",
  "kind": "language",
  "tags": [
    "lambdas",
    "bind_evaluation_time"
  ],
  "knowledge_points": [
    "bind 创建时先求值普通实参",
    "Lambda 函数体在调用时求值",
    "嵌套 bind 在调用外层对象时求值",
    "用确定的逻辑时钟观察差异"
  ],
  "prerequisites": [
    "advanced.lambdas.bind_move_storage",
    "advanced.lambdas.lambda_captures",
    "advanced.lambdas.bind_reference_storage"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/functional/bind.html"
  ]
}
*/

#include <cassert>
#include <functional>

int combine(int time, int offset) { return time + offset; }
int main() {
    using std::placeholders::_1;
    int clock = 10;
    // 普通绑定实参在创建 bind 时求值, 此处保存 13.
    // 用 clock + 3 和占位符 _1 绑定 combine 的两个参数, 得到早求值的绑定对象 early.
    auto early = std::bind(combine, clock + 3, _1);
    auto late = [&clock](int offset) { return combine(clock + 3, offset); };
    // 嵌套 bind 在外层调用时求值, 与 Lambda 函数体一样读取那时的 clock.
    // 在外层 std::bind 的第一个绑定实参位置传入内层绑定对象, 用外层结果初始化 nested.
    auto nested = std::bind(combine, std::bind(std::plus<int>{}, std::ref(clock), 3), _1);
    clock = 20;
    int first = early(1);
    int second = late(1);
    int third = nested(1);
    assert(first == 14 && second == 24 && third == 24);
}
