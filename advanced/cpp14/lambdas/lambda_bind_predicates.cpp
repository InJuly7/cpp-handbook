/* demo-meta
{
  "id": "advanced.lambdas.lambda_bind_predicates",
  "learned": true,
  "title": "Lambda 短路与 bind 谓词组合",
  "standard": "c++14",
  "section": "lambdas",
  "kind": "language",
  "tags": [
    "lambdas",
    "lambda_bind_predicates"
  ],
  "knowledge_points": [
    "透明比较函数适配不同数值类型",
    "嵌套 bind 将多个结果交给逻辑函数",
    "函数调用需要先求值两个实参",
    "Lambda 中的逻辑与保留短路行为"
  ],
  "prerequisites": [
    "advanced.lambdas.generic_lambda",
    "advanced.lambdas.bind_evaluation_time"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/functional/less_equal_void.html",
    "https://en.cppreference.com/w/cpp/utility/functional/bind.html"
  ]
}
*/

#include <cassert>
#include <functional>

int main() {
    using std::placeholders::_1;
    // 两个内层 bind 共享占位符 _1, 都取调用 between 时的第一个实参.
    // std::logical_and<>{}(std::less_equal<>{}(2, _1), std::less_equal<>{}(_1, 6))
    // std::logical_and<> 是标准库提供的逻辑与函数对象, 执行 && 运算.
    auto between = std::bind(std::logical_and<>{}, std::bind(std::less_equal<>{}, 2, _1), std::bind(std::less_equal<>{}, _1, 6));
    // 调用 between(4.5) 时, _1 在第一个比较中是右操作数, 在第二个比较中是左操作数.
    // std::less_equal<> 是标准库提供的小于等于比较函数对象, 执行 <= 运算.
    // std::less_equal<> 可以比较不同类型, 两个比较结果传给 std::logical_and<>.
    // std::logical_and<>{}(2 <= 4.5, 4.5 <= 6)
    assert(between(3) && between(4.5) && !between(9));

    int first_calls = 0, second_calls = 0;
    auto first = [&first_calls](int value) {
        ++first_calls;
        return value >= 0;
    };
    auto second = [&second_calls](int value) {
        ++second_calls;
        return value <= 6;
    };

    // 两个 _1 都取调用 bound 时的第一个实参, 分别传给 first 和 second.
    // std::logical_and<>{}(first(_1), second(_1))
    // bound(-1) 相当于 std::logical_and<>{}(first(-1), second(-1)).
    auto bound = std::bind(std::logical_and<>{}, std::bind(first, _1), std::bind(second, _1));
    // 调用 logical_and 前要算出两个实参, 所以两个谓词都会执行, 先后顺序未指定.
    bool bound_result = bound(-1);
    assert(!bound_result && first_calls == 1 && second_calls == 1);

    first_calls = second_calls = 0;
    // direct(-1) 直接用内建 &&. first(-1) 返回 false, 因此跳过 second(-1).
    auto direct = [&first, &second](int value) { return first(value) && second(value); };
    bool direct_result = direct(-1);
    assert(!direct_result && first_calls == 1 && second_calls == 0);

    first_calls = second_calls = 0;
    direct_result = direct(9);
    assert(!direct_result && first_calls == 1 && second_calls == 1);
}
