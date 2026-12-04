/* demo-meta
{
  "id": "advanced.lambdas.lambda_bind_predicates",
  "learned": false,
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
    auto between = std::bind(std::logical_and<>{}, std::bind(std::less_equal<>{}, 2, _1), std::bind(std::less_equal<>{}, _1, 6));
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
    auto bound = std::bind(std::logical_and<>{}, std::bind(first, _1), std::bind(second, _1));
    // 调用 logical_and 函数前两个实参都要先求值, 因而两个谓词都会执行.
    bool bound_result = bound(-1);
    assert(!bound_result && first_calls == 1 && second_calls == 1);
    first_calls = second_calls = 0;
    // Lambda 函数体直接使用内建 &&, 左边为 false 时短路跳过右边.
    auto direct = [&first, &second](int value) { return first(value) && second(value); };
    bool direct_result = direct(-1);
    assert(!direct_result && first_calls == 1 && second_calls == 0);
    // 只检查调用次数, 不假定 bind 的两个实参的求值顺序.
}
