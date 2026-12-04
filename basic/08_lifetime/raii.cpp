/* demo-meta
{
  "id": "basic.08_lifetime.raii",
  "learned": false,
  "title": "RAII 与禁止拷贝的资源所有者",
  "standard": "c++98",
  "section": "08_lifetime",
  "kind": "idiom",
  "tags": [
    "lifetime",
    "raii"
  ],
  "prerequisites": [
    "basic.08_lifetime.new_delete",
    "basic.08_lifetime.destructor"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/raii.html"
  ],
  "knowledge_points": [
    "构造时取得资源",
    "析构时释放资源",
    "私有且未定义的拷贝操作限制复制"
  ]
}
*/

#include <cassert>

class OwnedInt {
    int* value_;
    // 将拷贝操作声明为私有且保持未定义, 让 OwnedInt 独占资源.
    OwnedInt(const OwnedInt&);
    OwnedInt& operator=(const OwnedInt&);

   public:
    explicit OwnedInt(int value) : value_(new int(value)) {}
    // 在 OwnedInt 的析构函数中对 value_ 使用 delete 表达式.
    // 构造取得资源, 析构自动释放, 把资源生存期绑定到对象生存期.
    ~OwnedInt() { delete value_; }
    int get() const { return *value_; }
};

int main() {
    OwnedInt value(7);
    assert(value.get() == 7);
}
