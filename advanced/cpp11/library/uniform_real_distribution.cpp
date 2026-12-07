/* demo-meta
{
  "id": "advanced.library.uniform_real_distribution",
  "learned": false,
  "title": "实数随机分布",
  "standard": "c++11",
  "section": "library",
  "kind": "library",
  "tags": [
    "library",
    "uniform_real_distribution"
  ],
  "knowledge_points": [
    "固定种子让示例可重复运行",
    "uniform_real_distribution 指定实数区间",
    "a 与 b 查询分布参数",
    "按分布契约检查采样范围"
  ],
  "prerequisites": [
    "advanced.library.random_engine"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/numeric/random/uniform_real_distribution.html"
  ]
}
*/

#include <cassert>
#include <random>

int main() {
    std::mt19937 engine(19);
    // 实数均匀分布的契约区间为 [a, b), 右端点排除在外.
    // 用 -1.0 和 1.0 初始化 double 类型的均匀实数分布 distribution.
    std::uniform_real_distribution<double> distribution(-1.0, 1.0);
    assert(distribution.a() == -1.0 && distribution.b() == 1.0);
    for (int i = 0; i < 32; ++i) {
        const double value = distribution(engine);
        assert(value >= distribution.a() && value < distribution.b());
    }
}
