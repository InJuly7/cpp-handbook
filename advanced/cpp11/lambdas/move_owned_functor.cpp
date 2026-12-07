/* demo-meta
{
  "id": "advanced.lambdas.move_owned_functor",
  "learned": false,
  "title": "手写拥有独占资源的函数对象",
  "standard": "c++11",
  "section": "lambdas",
  "kind": "language",
  "tags": [
    "lambdas",
    "move_owned_functor"
  ],
  "knowledge_points": [
    "构造函数将资源移动到函数对象成员",
    "operator() 提供调用接口",
    "隐式移动转移函数对象的成员资源"
  ],
  "prerequisites": [
    "advanced.library.unique_ptr",
    "basic.15_algorithms.functor_transform",
    "advanced.object_model.implicit_move_generation"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/functional.html"
  ]
}
*/

#include <cassert>
#include <memory>
#include <utility>

class Read {
    std::unique_ptr<int> value_;

   public:
    // 把独占资源移动进成员, 函数对象自己拥有调用期间所需的数据.
    // 定义 Read 的构造函数, 将形参 value 的独占资源移动到成员 value_.
    explicit Read(std::unique_ptr<int>&& value) : value_(std::move(value)) {}
    int operator()() const { return *value_; }
};
int main() {
    std::unique_ptr<int> owner(new int(5));
    Read read(std::move(owner));
    // 隐式移动构造继续转移成员的所有权, 调用改用新的 moved 对象.
    Read moved(std::move(read));
    assert(!owner && moved() == 5);
}
