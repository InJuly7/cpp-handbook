/* demo-meta
{
  "id": "basic.08_lifetime.rule_of_three",
  "learned": false,
  "title": "资源类的深拷贝",
  "standard": "c++98",
  "section": "08_lifetime",
  "kind": "idiom",
  "tags": [
    "lifetime",
    "rule_of_three"
  ],
  "prerequisites": [
    "basic.08_lifetime.raii",
    "basic.08_lifetime.copy_constructor",
    "basic.08_lifetime.copy_assignment"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/rule_of_three.html"
  ],
  "knowledge_points": [
    "析构, 拷贝构造与拷贝赋值配套",
    "动态资源深拷贝",
    "拷贝后独立修改"
  ]
}
*/

#include <cassert>

class OwnedInt {
    int* value_;

   public:
    explicit OwnedInt(int value) : value_(new int(value)) {}
    ~OwnedInt() { delete value_; }
    // 深拷贝分配新的 int, 让两个 OwnedInt 分别拥有自己的资源.
    OwnedInt(const OwnedInt& other) : value_(new int(*other.value_)) {}
    OwnedInt& operator=(const OwnedInt& other) {
        // 单个 int 的赋值也适用于自赋值.
        *value_ = *other.value_;
        return *this;
    }
    int get() const { return *value_; }
    void set(int value) { *value_ = value; }
};

int main() {
    OwnedInt a(3);
    OwnedInt b(a);
    b.set(8);
    assert(a.get() == 3 && b.get() == 8);
    a = b;
    b.set(9);
    assert(a.get() == 8 && b.get() == 9);
}
