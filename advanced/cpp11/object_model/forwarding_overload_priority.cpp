/* demo-meta
{
  "id": "advanced.object_model.forwarding_overload_priority",
  "learned": false,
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

enum Route { indexed, forwarded };
Route select(int) { return indexed; }
template <class T>
Route select(T&&) {
    return forwarded;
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
    assert(select("tree") == forwarded);
    // 若转发分支用 short 构造 std::string, 重载虽匹配但函数体会编译失败.
}
