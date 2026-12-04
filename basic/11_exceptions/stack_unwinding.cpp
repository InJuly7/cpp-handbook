/* demo-meta
{
  "id": "basic.11_exceptions.stack_unwinding",
  "learned": false,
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
        throw 7;
        // 到达 catch 前会展开栈并析构 guard, 所以 released 已变为 true.
    } catch (int code) {
        caught = code == 7;
    }
    assert(caught && released);
}
