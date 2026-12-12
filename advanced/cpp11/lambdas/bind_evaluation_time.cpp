/* demo-meta
{
  "id": "advanced.lambdas.bind_evaluation_time",
  "learned": true,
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
    "advanced.lambdas.lambda_captures",
    "advanced.lambdas.bind_reference_storage",
    "advanced.library.reference_wrapper"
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
    // 创建 early 时就计算 clock + 3, 把结果 13 绑定给 combine 的形参 time.
    // _1 表示调用 early 时再传入 offset.
    // combine(clock + 3, _1);
    auto early = std::bind(combine, clock + 3, _1);
    // late 按引用捕获 clock, 调用 late 时才计算 clock + 3.
    auto late = [&clock](int offset) { return combine(clock + 3, offset); };

    // 内层 std::bind 保存 std::plus<int>{}, clock 的引用包装器和整数 3.
    // 调用 nested 时, 内层用 std::plus<int> 把当前的 clock 和 3 相加.
    // 外层把这个和传给 combine 的 time, 用 _1 取调用实参传给 offset.
    // std::plus<int>{}(std::ref(clock), 3)
    // combine(std::plus<int>{}(std::ref(clock), 3), _1)
    auto nested = std::bind(combine, std::bind(std::plus<int>{}, std::ref(clock), 3), _1);

    clock = 20;
    // early(1) 调用 combine(13, 1), 仍然得到 14.
    int first = early(1);
    // late(1) 和 nested(1) 都先算出 20 + 3, 再调用 combine(23, 1).
    int second = late(1);
    int third = nested(1);
    assert(first == 14 && second == 24 && third == 24);
}
