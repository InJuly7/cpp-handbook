/* demo-meta
{
  "id": "advanced.library.random_engine",
  "learned": false,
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
    // 用种子 7 初始化随机数引擎 first.
    std::mt19937 first(7);
    // 相同引擎类型和种子形成相同初态, 后续相同调用产生相同序列.
    std::mt19937 second(7);
    auto first_value = first();
    auto second_value = second();
    assert(first_value == second_value);
    // 整数分布包含两端边界, 此处范围为 [2, 5].
    // 用上下界 2 和 5 初始化 int 类型的均匀整数分布 distribution.
    std::uniform_int_distribution<int> distribution(2, 5);
    for (int i = 0; i < 20; ++i) {
        int value = distribution(first);
        assert(value >= 2 && value <= 5);
    }
}
