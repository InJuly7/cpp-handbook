/* demo-meta
{
  "id": "basic.18_language_topics.mutable",
  "title": "const 对象中的 mutable 缓存",
  "standard": "c++98",
  "section": "18_language_topics",
  "kind": "language",
  "tags": [
    "language_topics",
    "mutable"
  ],
  "prerequisites": [
    "basic.07_classes.struct"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/cv.html"
  ]
}
*/

#include <cassert>

class Square {
    int side_;
    mutable int calls_;
public:
    explicit Square(int side) : side_(side), calls_(0) {}
    int area() const { ++calls_; return side_ * side_; }
    int calls() const { return calls_; }
};

int main() {
    const Square square(3);
    int area = square.area();
    assert(area == 9 && square.calls() == 1);
}
