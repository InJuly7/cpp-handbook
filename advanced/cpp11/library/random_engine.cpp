/* demo-meta
{
  "id": "advanced.library.random_engine",
  "title": "随机引擎与分布",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "random_engine"
  ],
  "knowledge_points": [
    "固定种子创建引擎",
    " 相同引擎状态产生相同序列",
    " 整数分布的闭区间边界"
  ],
  "prerequisites": [
    "advanced.type_system.auto_deduction",
    "basic.03_control_flow.for_loop"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/numeric/random.html"
  ]
}
*/

#include <cassert>
#include <random>

int main() {
    std::mt19937 first(7);
    std::mt19937 second(7);
    auto first_value = first();
    auto second_value = second();
    assert(first_value == second_value);
    std::uniform_int_distribution<int> distribution(2, 5);
    for (int i = 0; i < 20; ++i) {
        int value = distribution(first);
        assert(value >= 2 && value <= 5);
    }
}
