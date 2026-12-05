/* demo-meta
{
  "id": "basic.08_lifetime.copy_assignment",
  "learned": true,
  "title": "拷贝赋值与自赋值",
  "standard": "c++98",
  "section": "08_lifetime",
  "kind": "language",
  "tags": [
    "lifetime",
    "copy_assignment"
  ],
  "prerequisites": [
    "basic.07_classes.constructor",
    "basic.07_classes.this_pointer"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/as_operator.html"
  ],
  "knowledge_points": [
    "operator=",
    "返回当前对象引用",
    "赋值给已有对象",
    "自赋值"
  ]
}
*/

#include <cassert>

class Value {
    int data_;

   public:
    explicit Value(int data) : data_(data) {}
    // 定义拷贝赋值运算符 operator=, 形参 other 为 const Value 左值引用, 返回 Value 左值引用.
    // 拷贝赋值更新已存在的对象, 与创建新对象的拷贝构造分开.
    Value& operator=(const Value& other) {
        data_ = other.data_;
        return *this;
    }
    int get() const { return data_; }
};

int main() {
    Value a(3);
    Value b(8);
    // 把 b 的数值 写进a, 返回 Value 引用绑定的是 Value a
    // 调用的是 a.operator=(b)
    Value& result = (a = b);
    assert(&result == &a);
    assert(a.get() == 8);
    const Value& alias = a;
    // a.operator=(alias) 自赋值
    a = alias;
    assert(a.get() == 8);
}
