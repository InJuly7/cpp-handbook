/* demo-meta
{
  "id": "basic.11_exceptions.stack_unwinding",
  "learned": true,
  "title": "异常展开与自动析构",
  "standard": "c++98",
  "section": "11_exceptions",
  "kind": "idiom",
  "tags": [
    "exceptions",
    "stack_unwinding"
  ],
  "prerequisites": [
    "basic.11_exceptions.throw_catch",
    "basic.08_lifetime.destructor"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/raii.html"
  ],
  "knowledge_points": [
    "异常展开自动对象栈",
    "展开时调用析构",
    "catch 接收异常值"
  ]
}
*/

#include <cassert>

class Guard {
    bool& released_;

   public:
    explicit Guard(bool& released) : released_(released) {}
    ~Guard() { released_ = true; }
};

int main() {
    bool released = false;
    bool caught = false;
    try {
        Guard guard(released);
        throw 7;  // 抛出 int 类型的异常, 值为 7.
        // 异常发生后,准备离开作用域,离开时候自动析构其中已构造的局部对象(guard), 这个过程称之为栈展开
    } catch (int code) { // code 自动用抛出的异常值初始化
        caught = code == 7;
    }
    assert(caught && released);
}
