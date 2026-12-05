/* demo-meta
{
  "id": "basic.07_classes.explicit_conversion",
  "learned": true,
  "title": "explicit 构造函数",
  "standard": "c++98",
  "section": "07_classes",
  "kind": "language",
  "tags": [
    "classes",
    "explicit_conversion"
  ],
  "prerequisites": [
    "basic.07_classes.constructor"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/explicit.html"
  ],
  "knowledge_points": [
    "explicit 单参数构造函数",
    "直接构造",
    "显式创建临时对象"
  ]
}
*/

#include <cassert>

class Count {
    int value_;

   public:
    // 定义带 explicit 说明符的 Count 构造函数, 形参 value 的类型是 int.
    // explicit 让这个单参数构造函数用于显式构造.
    explicit Count(int value) : value_(value) {}
    int value() const { return value_; }
};

int main() {
    Count direct(3);
    Count converted = Count(5);
    assert(direct.value() == 3 && converted.value() == 5);
    // 若不加 explicit, 可将 int 类型的字面值 3 隐式转换为 Count, 用于初始化 implicit.
    // explicit 禁止通过这个构造函数进行隐式转换, 因此下面的复制初始化不允许.
    /*
     * 错误用法, 不执行:
     * 复制初始化不能使用 explicit 构造函数进行隐式转换.
     * GCC 14 诊断示例:
     * conversion from 'int' to non-scalar type 'Count' requested
     * Count implicit = 3;
     */
}
