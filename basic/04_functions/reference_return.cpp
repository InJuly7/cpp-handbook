/* demo-meta
{
  "id": "basic.04_functions.reference_return",
  "learned": true,
  "title": "函数返回引用",
  "standard": "c++98",
  "section": "04_functions",
  "kind": "language",
  "tags": [
    "functions",
    "reference_return"
  ],
  "knowledge_points": [
    "返回类型 int 与 int& 的区别",
    "用返回的引用绑定原对象",
    "按值接收引用返回结果会复制值",
    "返回左值引用的调用可作为赋值左侧",
    "被引用对象必须在使用返回引用时仍然存活"
  ],
  "prerequisites": [
    "basic.04_functions.reference_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/reference.html",
    "https://en.cppreference.com/w/cpp/language/return.html"
  ]
}
*/

#include <cassert>

// 定义函数 copy_value, 形参 value 是 int 左值引用, 返回类型为 int.
// return value 复制所绑定对象的值, 不返回该对象的引用.
int copy_value(int& value) { return value; }

// 定义函数 access, 形参 value 是 int 左值引用, 返回类型为 int 左值引用.
// return value 返回 value 所绑定对象的引用; 两处 & 分别属于返回类型和形参类型.
int& access(int& value) { return value; }

int main() {
    int number = 3;
    int copied = copy_value(number);
    // 用 access(number) 返回的引用初始化 alias, alias 绑定到 number.
    int& alias = access(number);
    alias = 7;
    assert(number == 7 && copied == 3);

    // snapshot 是 int 对象, 用 number 的当前值初始化, 不成为 number 的别名.
    int snapshot = access(number);
    number = 9;
    assert(alias == 9 && snapshot == 7);

    // 将 12 赋给 access(number) 所指代的 number; 该调用表达式是左值.
    access(number) = 12;
    assert(number == 12 && alias == 12 && snapshot == 7);

    // number 在以上调用结束后仍然存活; 返回引用不会延长被引用对象的生命周期.
    /*
     * 错误用法, 不执行:
     * 函数结束时 local 的生命周期结束, 返回的引用悬空; 此函数应定义在命名空间作用域.
     * GCC 14 警告示例:
     * reference to local variable 'local' returned [-Wreturn-local-addr]
     * int& bad() { int local = 0; return local; }
     */
}
