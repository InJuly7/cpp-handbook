/* demo-meta
{
  "id": "advanced.library.random_engine",
  "learned": true,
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
    // 用种子 7 初始化两个独立的 std::mt19937 随机数引擎.
    std::mt19937 first(7);
    std::mt19937 second(7);
    // first() 取出一个数并推进 first 的状态, second 还停在起点.
    auto first_value = first();
    // 引擎类型和种子相同, 两个序列相同. 这里比较各自取出的第一个数.
    auto second_value = second();
    assert(first_value == second_value);

    // 用 2 和 5 初始化均匀整数分布 distribution, 两端都包含, 可取 2, 3, 4, 5.
    std::uniform_int_distribution<int> distribution(2, 5);
    for (int i = 0; i < 20; ++i) {
        // distribution(first) 从引擎 first 取数, 按分布生成一个区间内的整数.
        // 将随机数引擎产生的数映射到 [2, 5] 区间.
        int value = distribution(first);
        assert(value >= 2 && value <= 5);
    }
}
