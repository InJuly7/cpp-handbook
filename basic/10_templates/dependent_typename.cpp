/* demo-meta
{
  "id": "basic.10_templates.dependent_typename",
  "learned": true,
  "title": "依赖类型与 typename",
  "standard": "c++98",
  "section": "10_templates",
  "kind": "language",
  "tags": [
    "templates",
    "dependent_typename"
  ],
  "prerequisites": [
    "basic.10_templates.class_template",
    "basic.14_containers.vector"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/dependent_name.html"
  ],
  "knowledge_points": [
    "依赖于模板参数的嵌套类型",
    "typename 消歧义",
    "使用容器 value_type"
  ]
}
*/

#include <cassert>
#include <vector>

// class Container 已明确 Container 是类型模板形参, 所以直接用它声明形参类型.
// const Container& values: values 是 const Container 类型的左值引用.
//
// 定义在类型内部的类型名叫嵌套类型; 此处具体是哪种类型, 取决于 Container. 即 依赖于模板参数的嵌套类型
//
// 编译器知道 Container 是类型, 但不知道内部的 value_type 也是类型.
// 其他类也可能把 value_type 定义为数据成员或枚举值. 用 typename 明确后面的名字是类型.
// typename 不创建新类型, 也不保证传入的类型一定有 value_type.
template <class Container>
typename Container::value_type first(const Container& values) {
    // values.front() 也依赖 Container, 但此处按成员函数调用解析, 不用 typename.
    // 实例化时再检查能否调用 front(), 以及结果能否用于返回.
    // first 按 value_type 返回值, 本例会复制首元素, 不返回引用.
    return values.front();
}

int main() {
    // 构造函数的两个实参是元素个数和每个元素的初始值, 即两个元素都是 7.
    std::vector<int> values(2, 7);
    // 形参 const Container&, 实参 std::vector<int> --> Container: std::vector<int>
    // 标准容器用 value_type 表示元素类型, 如 std::vector<int>::value_type 就是 int.
    assert(first(values) == 7);
}
