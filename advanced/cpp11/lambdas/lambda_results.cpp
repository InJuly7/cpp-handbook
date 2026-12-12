/* demo-meta
{
  "id": "advanced.lambdas.lambda_results",
  "learned": true,
  "title": "Lambda 显式返回类型与分支结果",
  "standard": "c++11",
  "section": "lambdas",
  "kind": "language",
  "tags": [
    "lambdas",
    "lambda_results"
  ],
  "knowledge_points": [
    "显式指定 Lambda 返回类型",
    "多分支返回同一结果类型",
    "花括号构造 pair 结果",
    "用结果字段表达成功与失败"
  ],
  "prerequisites": [
    "advanced.lambdas.lambda_captures",
    "advanced.type_system.trailing_return",
    "basic.16_utilities.pair"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/lambda.html"
  ]
}
*/

#include <cassert>
#include <utility>

int main() {
    // 显式给出返回类型, 两处分支的花括号都据此构造 pair 结果.
    // 用 Lambda 初始化 square_if_small, 尾置返回类型为 std::pair<bool, int>.
    auto square_if_small = [](int input) -> std::pair<bool, int> {
        if (input < 0 || input > 5) {
            return {false, 0};
        }
        return {true, input * input};
    };
    auto accepted = square_if_small(3);
    auto below = square_if_small(-1);
    auto above = square_if_small(6);
    assert(accepted.first && accepted.second == 9);
    assert(!below.first && below.second == 0);
    assert(!above.first && above.second == 0);
}
