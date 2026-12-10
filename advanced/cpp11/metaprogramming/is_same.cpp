/* demo-meta
{
  "id": "advanced.metaprogramming.is_same",
  "learned": true,
  "title": "is_same 判断类型相同",
  "standard": "c++11",
  "section": "metaprogramming",
  "kind": "library",
  "tags": [
    "metaprogramming",
    "is_same"
  ],
  "knowledge_points": [
    "通过 value 读取类型比较结果",
    "类型别名和原类型相同",
    "const 和引用影响比较结果"
  ],
  "prerequisites": [
    "advanced.constant_evaluation.static_assert",
    "basic.01_values.enum_typedef",
    "basic.01_values.constants",
    "basic.04_functions.reference_parameters"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/types/is_same.html"
  ]
}
*/

#include <type_traits>

typedef int Count;

int main() {
    // 读取 std::is_same<Count, int>::value, 检查 Count 和 int 是否是同一类型.
    // 取 std::is_same<> 的静态成员 value, :: 作用域解析运算符, 到左边的作用域找右边的名字
    static_assert(std::is_same<Count, int>::value, "same type");
    // int, const int 和 int& 是不同的类型.
    static_assert(!std::is_same<int, const int>::value, "const changes the type");
    static_assert(!std::is_same<int, int&>::value, "reference changes the type");
}
