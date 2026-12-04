/* demo-meta
{
  "id": "basic.08_lifetime.copy_constructor",
  "learned": true,
  "title": "拷贝构造独立对象",
  "standard": "c++98",
  "section": "08_lifetime",
  "kind": "language",
  "tags": [
    "lifetime",
    "copy_constructor"
  ],
  "prerequisites": [
    "basic.07_classes.constructor",
    "basic.07_classes.const_member"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/copy_constructor.html"
  ],
  "knowledge_points": [
    "拷贝构造函数",
    "const 引用拷贝源",
    "拷贝后对象独立修改"
  ]
}
*/

#include <cassert>

class Value {
    int data_;

   public:
    explicit Value(int data) : data_(data) {}
    // 定义 Value 的拷贝构造函数, 拷贝源 other 是 const Value 左值引用.
    // 拷贝构造从已有对象创建新对象, 各自保存独立的 data_.
    Value(const Value& other) : data_(other.data_) {}
    int get() const { return data_; }
    void set(int data) { data_ = data; }
};

int main() {
    Value original(3);
    Value copy(original);
    copy.set(8);
    assert(original.get() == 3 && copy.get() == 8);
}
