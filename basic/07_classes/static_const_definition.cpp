/* demo-meta
{
  "id": "basic.07_classes.static_const_definition",
  "learned": false,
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
    static const int limit = 3;
};
struct Referenced {
    static const int limit = 5;
};
// 绑定引用需要成员的存储定义; 类内已给初值, 类外提供定义.
const int Referenced::limit;
int read_value(int value) { return value; }
int read_reference(const int& value) { return value; }
int main() {
    // 这里按值读取整型常量, 仅有类内初始化即可.
    int value = read_value(ValueOnly::limit);
    int referenced = read_reference(Referenced::limit);
    assert(value == 3 && referenced == 5);
    // read_reference(ValueOnly::limit); 引用使用需要相应的类外定义.
}
