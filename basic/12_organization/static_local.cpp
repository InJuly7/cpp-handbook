/* demo-meta
{
  "id": "basic.12_organization.static_local",
  "learned": true,
  "title": "局部静态变量",
  "standard": "c++98",
  "section": "12_organization",
  "kind": "language",
  "tags": [
    "organization",
    "static_local"
  ],
  "prerequisites": [
    "basic.01_values.scope",
    "basic.04_functions.value_parameters",
    "basic.02_operators.assignment_increment"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/storage_duration.html"
  ],
  "knowledge_points": [
    "局部静态变量初始化",
    "状态跨调用保留",
    "连续调用返回不同编号"
  ]
}
*/

#include <cassert>

int next_number() {
    // 定义局部静态 int 变量 number, 用 0 初始化它.
    // 不写初始值, int类型自动初始化0, 类类型会调用默认构造函数
    // 局部静态对象只初始化一次, 离开函数后仍保存状态供下次调用.
    static int number = 0;
    return ++number;
}

int main() {
    int first = next_number();
    int second = next_number();
    assert(first == 1 && second == 2);
}
