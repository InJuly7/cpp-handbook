/* demo-meta
{
  "id": "advanced.library.uniform_real_distribution",
  "learned": true,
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
    // 用固定种子 19 初始化 engine, 每次运行都从相同的引擎状态开始.
    std::mt19937 engine(19);
    // 用 -1.0 和 1.0 初始化均匀实数分布 distribution. 区间 [-1.0, 1.0) 包含左端点, 排除右端点.
    std::uniform_real_distribution<double> distribution(-1.0, 1.0);
    // [a, b)
    // a() 和 b() 读取设置的上下界, 不会生成随机数.
    assert(distribution.a() == -1.0 && distribution.b() == 1.0);
    for (int i = 0; i < 32; ++i) {
        // 每次调用 distribution(engine) 生成一个 double, 逐个检查它是否落在区间内.
        // 将随机数引擎产生的数映射到 [-1.0, 1.0) 区间.
        const double value = distribution(engine);
        assert(value >= distribution.a() && value < distribution.b());
    }
}
