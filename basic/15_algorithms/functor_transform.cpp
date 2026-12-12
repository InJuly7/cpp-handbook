/* demo-meta
{
  "id": "basic.15_algorithms.functor_transform",
  "learned": true,
  "title": "函数对象与 transform",
  "standard": "c++98",
  "section": "15_algorithms",
  "kind": "library",
  "tags": [
    "algorithms",
    "functor_transform"
  ],
  "prerequisites": [
    "basic.07_classes.constructor",
    "basic.05_arrays.array"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/algorithm/transform.html"
  ],
  "knowledge_points": [
    "operator() 函数对象",
    "对象保存运算参数",
    "transform 逐元素写入目标区间"
  ]
}
*/

#include <cassert>
#include <algorithm>

struct Multiply {
    int factor;
    explicit Multiply(int value) : factor(value) {}
    // 定义 const 函数调用运算符 operator(), 形参和返回类型都是 int.
    // operator() 让对象可像函数一样调用, factor 保存这次变换的倍率.
    int operator()(int value) const { return value * factor; }
};

int main() {
    int values[] = {1, 2, 3};
    int result[3] = {0, 0, 0};
    // transform 对每个输入元素调用函数对象, 依次写入目标区间.
    // transform 遍历输入区间, 对每个元素调用 Multiply 对象的 operator() 操作, 将返回值依次写入result
    // 如果一个类实例支持通过 operator() 像函数一样调用, 就称实例为函数对象 也叫仿函数
    Multiply m(3);
    // m.operator()(values[0]) 与 m(values[0]) 调用同一个函数调用运算符.
    std::transform(values, values + 3, result, m);
    assert(result[0] == 3 && result[2] == 9);
}
