/* demo-meta
{
  "id": "advanced.object_model.forwarding_overload_priority",
  "learned": true,
  "title": "转发重载与整数提升的竞争",
  "standard": "c++11",
  "section": "object_model",
  "kind": "language",
  "tags": [
    "object_model",
    "forwarding_overload_priority"
  ],
  "knowledge_points": [
    "转发引用可精确匹配 short 左值",
    "普通 int 重载需要整数提升",
    "匹配同样好时普通函数优于模板",
    "先观察重载选择再检查函数体可用性"
  ],
  "prerequisites": [
    "advanced.object_model.forwarding_references",
    "basic.04_functions.overloading"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/overload_resolution.html"
  ]
}
*/

#include <cassert>
#include <string>
#include <utility>

enum Route { indexed, forwarded };
Route select(int) { return indexed; }
template <class T>
Route select(T&&) {
    return forwarded;
}

// 先观察重载选择再检查函数体可用性
void select_(int) {}
template <class T>
void select_(T&& value) {
    std::string text(std::forward<T>(value));
}
int main() {
    short index = 2;
    int exact = 3;
    std::string label = "tree";
    // short 左值可精确匹配转发模板; 普通 int 重载还需要整数提升.
    // 用 short 左值 index 调用 select, 选中转发引用形参的函数模板.
    assert(select(index) == forwarded);
    // int 的两种候选匹配同样好时, 普通函数优于函数模板.
    assert(select(exact) == indexed);
    assert(select(3) == indexed);
    assert(select(label) == forwarded);
    // T--> const char (&)[5] 含 5 个 const char 元素的数组的左值引用
    assert(select("tree") == forwarded);

    // 模板优先
    select_("tree");
    // 普通函数与模板都匹配上 普通函数优先
    select_(static_cast<int>(index));
    /*
     * 错误用法, 不执行:
     * short 左值优先匹配转发模板, 但实例化函数体时无法用 short 构造 std::string.
     * GCC 14 诊断示例:
     * no matching function for call to 'std::__cxx11::basic_string<char>::basic_string(short int&)'
     * invalid conversion from 'short int' to 'const char*' [-fpermissive]
     * select_(index);
     */
}
