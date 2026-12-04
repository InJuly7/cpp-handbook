/* demo-meta
{
  "id": "basic.09_inheritance.multiple_inheritance",
  "learned": false,
  "title": "多重继承与基类接口转换",
  "standard": "c++98",
  "section": "09_inheritance",
  "kind": "language",
  "tags": [
    "inheritance",
    "multiple_inheritance"
  ],
  "knowledge_points": [
    "通过两个公有基类接口访问同一对象",
    "各接口的虚函数分派",
    "dynamic_cast 横向转换",
    "已知派生对象的安全向下转换"
  ],
  "prerequisites": [
    "basic.09_inheritance.abstract_class",
    "basic.09_inheritance.dynamic_cast"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/derived_class.html"
  ]
}
*/

#include <cassert>

struct Reader {
    virtual ~Reader() {}
    virtual int read() const = 0;
};
struct Writer {
    virtual ~Writer() {}
    virtual void write(int value) = 0;
};
// 定义 Cell, 同时公有继承 Reader 和 Writer 两个基类, 称为多重继承.
class Cell : public Reader, public Writer {
    int value_;

   public:
    Cell() : value_(3) {}
    virtual int read() const { return value_; }
    virtual void write(int value) { value_ = value; }
};
int main() {
    Cell cell;
    Reader* reader = &cell;
    Writer* writer = &cell;
    writer->write(7);
    assert(reader->read() == 7);
    // 从同一 Cell 的 Reader 接口横向转换到 Writer 接口.
    Writer* sideways = dynamic_cast<Writer*>(reader);
    assert(sideways != 0);
    sideways->write(9);
    assert(reader->read() == 9);
    // 这里已知 writer 来自 cell, 因而可以静态向下转换回 Cell*.
    Cell* complete = static_cast<Cell*>(writer);
    complete->write(11);
    assert(reader->read() == 11);
}
