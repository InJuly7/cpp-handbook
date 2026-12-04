/* demo-meta
{
  "id": "basic.18_language_topics.mutable",
  "learned": false,
  "title": "const 对象中的 mutable 缓存",
  "standard": "c++98",
  "section": "18_language_topics",
  "kind": "language",
  "tags": [
    "language_topics",
    "mutable"
  ],
  "prerequisites": [
    "basic.07_classes.const_member"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/cv.html"
  ],
  "knowledge_points": [
    "mutable 成员",
    "const 成员函数更新辅助状态",
    "const 对象保留只读接口"
  ]
}
*/

#include <cassert>

class Square {
    int side_;
    // 声明 mutable int 数据成员 calls_.
    // mutable 允许 const 成员函数更新该成员, 用于记录辅助状态.
    mutable int calls_;

   public:
    explicit Square(int side) : side_(side), calls_(0) {}
    int area() const {
        ++calls_;
        return side_ * side_;
    }
    int calls() const { return calls_; }
};

int main() {
    const Square square(3);
    int area = square.area();
    assert(area == 9 && square.calls() == 1);
}
