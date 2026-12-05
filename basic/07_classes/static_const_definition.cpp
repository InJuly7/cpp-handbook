/* demo-meta
{
  "id": "basic.07_classes.static_const_definition",
  "learned": true,
  "title": "静态常量的值使用与引用使用",
  "standard": "c++98",
  "section": "07_classes",
  "kind": "language",
  "tags": [
    "07_classes",
    "static_const_definition"
  ],
  "knowledge_points": [
    "类内整数常量初始化可供常量表达式使用",
    "绑定引用时静态数据成员需要定义",
    "类外定义保持同一初始值"
  ],
  "prerequisites": [
    "basic.07_classes.static_member",
    "basic.04_functions.const_reference"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/static.html"
  ]
}
*/

#include <cassert>

struct ValueOnly {
    // 类内给出常量值 3, 可用于常量表达式, 例如数组长度.
    static const int limit = 3;
};
struct Referenced {
    static const int limit = 5;
};
// 引用绑定 Referenced::limit 时需要类外定义.
// 初值已在类内给出, 这里不再写 = 5; 定义的仍是同一个成员.
const int Referenced::limit;
/*
 * 错误用法, 不执行:
 * 类内已给初值, 类外不能重复初始化; 此例替换上面的类外定义.
 * GCC 14 诊断示例:
 * duplicate initialization of 'Referenced::limit'
 * const int Referenced::limit = 5;
 */

struct DeclaredOnly {
    // 这里只声明静态常量 limit, 没有给出初值.
    static const int limit;
};
// 类内没有初值时, 在类外定义并初始化; 按值读取时也需要这个定义.
const int DeclaredOnly::limit = 7;

int read_value(int value) { return value; }
int read_reference(const int& value) { return value; }
int main() {
    // 这里按值读取整型常量, 仅有类内初始化即可.
    int value = read_value(ValueOnly::limit);
    int referenced = read_reference(Referenced::limit);
    int declared = read_value(DeclaredOnly::limit);
    assert(value == 3 && referenced == 5 && declared == 7);

    /*
     * 错误用法, 不执行:
     * ValueOnly::limit 缺少类外定义, 链接报错.
     * GNU ld 诊断示例:
     * undefined reference to `ValueOnly::limit'
     * read_reference(ValueOnly::limit);
     *
     * 创建 ValueOnly 对象也不能代替静态成员的定义, 链接报错.
     * GNU ld 诊断示例:
     * undefined reference to `ValueOnly::limit'
     * ValueOnly object;
     * read_reference(object.limit);
     *
     * 若删去类外定义, 按值读取 DeclaredOnly::limit 也缺少定义, 链接报错.
     * GNU ld 诊断示例:
     * undefined reference to `DeclaredOnly::limit'
     * // 删去上面的 const int DeclaredOnly::limit = 7;
     * read_value(DeclaredOnly::limit);
     */
}
