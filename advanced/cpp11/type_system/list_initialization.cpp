/* demo-meta
{
  "id": "advanced.type_system.list_initialization",
  "learned": true,
  "title": "列表初始化",
  "standard": "c++11",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "list_initialization"
  ],
  "knowledge_points": [
    "花括号初始化标量",
    " 空列表零初始化",
    " 花括号初始化聚合",
    " 收窄转换的编译边界"
  ],
  "prerequisites": [
    "basic.07_classes.struct",
    "basic.02_operators.conversions"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/list_initialization.html"
  ]
}
*/

#include <cassert>

struct Point {
    int x;
    int y;
};

class Size {
   public:
    Size(int width, int height) : width_(width), height_(height) {}
    int get_width() { return width_; }
    int get_height() { return height_; }

   private:
    int width_;
    int height_;
};

int main() {
    // 空花括号把 int 值初始化为 0, 非空花括号给出初值.
    // 用空列表对 zero 进行值初始化, 用 {3} 对 count 进行直接列表初始化.
    int zero{};
    int count{3};
    // 用 {2, 4} 对 Point 对象 point 进行聚合初始化.
    Point point{2, 4};
    assert(zero == 0 && count == 3);
    assert(point.x == 2 && point.y == 4);

    // 通过 Point{} 创建临时对象, 列表初始化/聚合初始化: 聚合类型+赋值顺序, 赋值给 point_
    Point point_ = Point{3, 4};
    assert(point_.x == 3 && point_.y == 4);

    // 通过传参 + 构造函数的方式初始化类实例为,列表初始化
    Size sz{10, 20};
    assert(sz.get_height() == 20 && sz.get_width() == 10);
    /*
     * 错误用法, 不执行:
     * 列表初始化禁止从 double 到 int 的收窄转换.
     * GCC 14 诊断示例:
     * narrowing conversion of '2.5e+0' from 'double' to 'int' [-Wnarrowing]
     * int narrowed{2.5};
     */
}
