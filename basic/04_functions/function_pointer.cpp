/* demo-meta
{
  "id": "basic.04_functions.function_pointer",
  "learned": true,
  "title": "函数指针与回调",
  "standard": "c++98",
  "section": "04_functions",
  "kind": "language",
  "tags": [
    "functions",
    "function_pointer"
  ],
  "prerequisites": [
    "basic.04_functions.value_parameters",
    "basic.06_pointers.address_dereference"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/pointer.html"
  ],
  "knowledge_points": [
    "函数指针声明",
    "函数地址",
    "通过函数指针调用",
    "回调参数"
  ]
}
*/

#include <cassert>

int square(int value) { return value * value; }
// operation 接收一个 int(int) 函数的指针, 调用由传入的函数决定.
int apply(int value, int (*operation)(int)) {
    // 通过 operation 调用传入的函数.
    return operation(value);
}

int main() {
    // 定义函数指针 operation, 指向形参和返回类型均为 int 的函数, 用 square 的地址初始化.
    // 括号把 operation 与 * 结合, 声明为函数指针.
    int (*operation)(int) = &square;
    // ^       ^      ^       ^
    // 返回类型 变量名  参数类型  square 的地址
    // 通过函数指针调用 square.
    assert(operation(4) == 16);
    // 回调参数: 用来接收并调用函数的函数指针参数 operation
    // apply(3, square)(自动转换为函数指针) == apply(3, &square)(显式取函数地址, 得到指向该函数的指针)
    assert(apply(3, square) == 9);
}
