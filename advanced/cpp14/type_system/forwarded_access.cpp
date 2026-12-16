/* demo-meta
{
  "id": "advanced.type_system.forwarded_access",
  "learned": true,
  "title": "转发容器与返回结果的生命周期",
  "standard": "c++14",
  "section": "type_system",
  "kind": "language",
  "tags": [
    "type_system",
    "forwarded_access"
  ],
  "knowledge_points": [
    "decltype(auto) 保留下标结果类型",
    "std::forward 保留容器值类别",
    "在临时容器销毁前提取元素值",
    "给稳定对象的引用保留生命周期"
  ],
  "prerequisites": [
    "advanced.type_system.decltype_auto",
    "advanced.object_model.perfect_forwarding"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/language/decltype.html"
  ]
}
*/

#include <cassert>
#include <cstddef>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

template <class Container>
decltype(auto) element(Container&& values, std::size_t index) {
    // std::forward 保留容器的值类别,
    // decltype(auto) 保留下标操作返回的左值引用.
    return std::forward<Container>(values)[index];
}

int main() {
    std::vector<std::string> names{"oak", "elm"};
    // alias 是 std::string&, 绑定到 names[0]. 给 alias 赋值就会修改这个元素.
    decltype(auto) alias = element(names, 0);
    static_assert(std::is_same<decltype(alias), std::string&>::value, "preserved reference");
    alias = "ash";

    // 临时 vector 是右值, 模板参数 Container 推导为 std::vector<std::string>.
    // 形参 values 的类型是 std::vector<std::string>&&, 但表达式 values 是左值.
    // std::forward<Container>(values) 将容器作为右值转发.
    // 容器是右值, operator[] 操作仍返回左值引用 std::string&. decltype(auto) 保留这个引用,
    // 所以 element 也返回 std::string&.
    // auto 按值推导出 std::string, 把 "fir" 复制给 owned. 语句结束时临时 vector 才销毁.
    auto owned = element(std::vector<std::string>{"fir"}, 0);
    assert(names[0] == "ash" && owned == "fir");
    /*
     * 错误用法, 不执行:
     * 临时容器随语句结束销毁, dangling 随即悬空, 后续通过它访问元素会产生未定义行为.
     * 此代码可以编译, 没有标准要求的编译报错.
     * auto& dangling = element(std::vector<std::string>{"fir"}, 0);
     */
}
