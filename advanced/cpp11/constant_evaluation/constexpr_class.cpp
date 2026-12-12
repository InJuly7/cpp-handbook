/* demo-meta
{
  "id": "advanced.constant_evaluation.constexpr_class",
  "learned": true,
  "title": "constexpr 构造与字面值类",
  "standard": "c++11",
  "section": "constant_evaluation",
  "kind": "language",
  "tags": [
    "constant_evaluation",
    "constexpr_class"
  ],
  "knowledge_points": [
    "constexpr 构造函数初始化成员",
    "constexpr 成员函数读取状态",
    "对象参与常量求值",
    "成员结果作为非类型模板实参"
  ],
  "prerequisites": [
    "advanced.constant_evaluation.constexpr_function",
    "basic.07_classes.constructor",
    "advanced.library.std_array"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/constexpr.html"
  ]
}
*/

#include <cassert>
#include <array>

class Rectangle {
    int width_;
    int height_;

   public:
    // 定义 constexpr 构造函数 Rectangle, 分别用 width 和 height 初始化对应成员.
    // constexpr 构造函数让 shape 能在编译期初始化
    constexpr Rectangle(int width, int height) : width_(width), height_(height) {}
    // 允许函数在编译期求值
    // 定义 constexpr const 成员函数 area, 返回 width_ 与 height_ 的乘积.
    constexpr int area() const { return width_ * height_; }
};
int main() {
    // constexpr 让 shape 在编译期完成构造, static_assert 在编译期求出 shape.area() 的值.
    constexpr Rectangle shape(2, 4);
    static_assert(shape.area() == 8, "constant member result");
    // 成员函数的结果作为非类型模板实参
    std::array<int, shape.area()> cells = {{}};
    assert(cells.size() == 8 && cells[0] == 0);
}
