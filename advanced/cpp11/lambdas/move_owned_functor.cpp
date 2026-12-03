/* demo-meta
{
  "id": "advanced.lambdas.move_owned_functor",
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
    "basic.15_algorithms.functor_transform"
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
    explicit Read(std::unique_ptr<int>&& value) : value_(std::move(value)) {}
    int operator()() const { return *value_; }
};
int main() {
    std::unique_ptr<int> owner(new int(5));
    Read read(std::move(owner));
    Read moved(std::move(read));
    assert(!owner && moved() == 5);
}
