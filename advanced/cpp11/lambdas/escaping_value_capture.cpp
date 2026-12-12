/* demo-meta
{
  "id": "advanced.lambdas.escaping_value_capture",
  "learned": true,
  "title": "让捕获值与闭包一起存活",
  "standard": "c++11",
  "section": "lambdas",
  "kind": "language",
  "tags": [
    "lambdas",
    "escaping_value_capture"
  ],
  "knowledge_points": [
    "按值捕获保存工厂中的局部数据",
    "返回闭包后仍可使用快照",
    "同步算法中的引用捕获依赖当前作用域"
  ],
  "prerequisites": [
    "advanced.lambdas.lambda_captures",
    "advanced.library.std_function"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/lambda.html"
  ]
}
*/

#include <cassert>
#include <algorithm>
#include <functional>
#include <vector>

std::function<bool(int)> make_filter() {
    int divisor = 3;
    // Lambda 表达式创建闭包对象, 闭包对象可在调用时使用创建时捕获的状态.
    // 返回的闭包拥有 divisor 的副本, 工厂函数返回后仍可安全调用.
    // 返回按值捕获 divisor 的 Lambda, 以该闭包构造 std::function<bool(int)> 结果.
    return [divisor](int value) { return value % divisor == 0; };
}
int main() {
    auto saved = make_filter();
    assert(saved(9) && !saved(10));
    int divisor = 2;
    std::vector<int> values{4, 6, 8};
    // 所有元素都满足谓词时, std::all_of 返回 true.
    bool all = std::all_of(values.begin(), values.end(), [&divisor](int value) { return value % divisor == 0; });
    assert(all);
    // 返回 [&divisor] 闭包会让它依赖已经结束的局部变量生命周期.
}
