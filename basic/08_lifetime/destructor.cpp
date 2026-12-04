/* demo-meta
{
  "id": "basic.08_lifetime.destructor",
  "learned": false,
  "title": "作用域结束与析构顺序",
  "standard": "c++98",
  "section": "08_lifetime",
  "kind": "language",
  "tags": [
    "lifetime",
    "destructor"
  ],
  "prerequisites": [
    "basic.07_classes.constructor",
    "basic.04_functions.reference_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/destructor.html"
  ],
  "knowledge_points": [
    "自动对象的作用域",
    "析构函数",
    "逆构造顺序析构",
    "引用记录析构轨迹"
  ]
}
*/

#include <cassert>

class Guard {
    int id_;
    int& trace_;

   public:
    Guard(int id, int& trace) : id_(id), trace_(trace) {}
    // 定义 Guard 的析构函数 ~Guard, 无返回类型和形参.
    // 离开作用域时调用析构函数; 后构造的 second 先析构, 轨迹为 21.
    ~Guard() { trace_ = trace_ * 10 + id_; }
};

int main() {
    int trace = 0;
    {
        Guard first(1, trace);
        Guard second(2, trace);
        assert(trace == 0);
    }
    assert(trace == 21);
}
