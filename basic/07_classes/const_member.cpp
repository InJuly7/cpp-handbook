/* demo-meta
{
  "id": "basic.07_classes.const_member",
  "learned": true,
  "title": "const 成员函数",
  "standard": "c++98",
  "section": "07_classes",
  "kind": "language",
  "tags": [
    "classes",
    "const_member"
  ],
  "prerequisites": [
    "basic.07_classes.constructor",
    "basic.01_values.constants"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/member_functions.html"
  ],
  "knowledge_points": [
    "const 成员函数",
    "const 对象调用只读接口",
    "可变对象调用修改接口"
  ]
}
*/

#include <cassert>

class Value {
    int data_;

   public:
    explicit Value(int data) : data_(data) {}
    // 定义 const 成员函数 get, 无形参, 返回类型为 int.
    // 末尾的 const 表示: 这个成员函数不能通过当前对象修改普通数据成员, 因此允许 const 对象调用它.
    int get() const { return data_; }
    // 修改接口用于可变对象, 与 const 读取接口分开.
    void set(int data) { data_ = data; }
};

int main() {
    Value mutable_value(3);
    mutable_value.set(5);
    const Value fixed(7);
    assert(mutable_value.get() == 5);
    assert(fixed.get() == 7);
}
