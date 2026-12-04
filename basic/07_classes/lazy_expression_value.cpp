/* demo-meta
{
  "id": "basic.07_classes.lazy_expression_value",
  "learned": false,
  "title": "延迟表达式与值物化",
  "standard": "c++98",
  "section": "07_classes",
  "kind": "language",
  "tags": [
    "07_classes",
    "lazy_expression_value"
  ],
  "knowledge_points": [
    "代理表达式保存操作数引用",
    "构造结果对象时完成求值",
    "物化结果独立于后续操作数变化"
  ],
  "prerequisites": [
    "basic.07_classes.explicit_conversion",
    "basic.07_classes.operator_overload"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/cast_operator.html"
  ]
}
*/

#include <cassert>

struct Value {
    int number;
    explicit Value(int n) : number(n) {}
};
struct Sum {
    const Value& left;
    const Value& right;
    Sum(const Value& a, const Value& b) : left(a), right(b) {}
    operator Value() const { return Value(left.number + right.number); }
};
Sum operator+(const Value& a, const Value& b) { return Sum(a, b); }
int main() {
    Value left(2), right(5);
    // 用重载加法表达式 left + right 初始化代理对象 pending, 其类型为 Sum.
    // 这里只保存操作数引用; 转成 Value 时才读取当时的值并求和.
    Sum pending = left + right;
    // 物化为 Value 得到独立快照; pending 仍会观察后续的操作数变化.
    Value snapshot = static_cast<Value>(pending);
    left.number = 10;
    Value later = static_cast<Value>(pending);
    assert(snapshot.number == 7 && later.number == 15);
    // 操作数在代理的整个使用期间保持存活.
}
