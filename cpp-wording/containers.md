# 容器与元素操作

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## 序列容器, 关联容器, 容器适配器

```cpp
// vector: 动态数组, 连续存储元素.
std::vector<int> container_1;
// deque: 双端队列, 支持两端插入; list: 双向链表.
std::deque<int> container_2;
std::list<int> container_3;
// array: 固定大小的标准容器, 不等同于原生数组. C++11 起.
std::array<int, 3> container_4 = {{1, 2, 3}};
// set: 有序唯一键集合; map: 有序键值映射.
std::set<int> container_5;
std::map<int, std::string> container_6;
// multiset 和 multimap 允许等价键重复; unordered_map 是无序关联容器.
std::multiset<int> container_7;
std::unordered_map<int, int> container_8;
// stack, queue, priority_queue 是容器适配器.
// 分别表达后进先出, 先进先出, 按优先级取出.
std::stack<int> container_9;
std::queue<int> container_10;
std::priority_queue<int> container_11;
```

## 插入, 置入, 删除, 容量, 键值访问

```cpp
// 默认构造空 vector, 随后添加和删除元素.
std::vector<int> container_1;
// 在尾部插入元素.
container_1.push_back(3);
// 在尾部原位构造元素, 转发元素构造实参. C++11 起.
container_1.emplace_back(5);
// size 是当前元素个数, capacity 是当前已分配存储可容纳的元素数.
// reserve 预留容量, 不增加元素个数.
container_1.reserve(10);
// 删除最后一个元素; pop_back 不返回被删除的值.
container_1.pop_back();
std::map<int, int> container_2;
// 按键访问; 键不存在时插入一个值初始化的映射值, 此处为 0.
container_2[7] += 1;
// insert 返回位置与是否插入成功; 相同键已存在时不覆盖原有值.
std::pair<std::map<int, int>::iterator, bool> object = container_2.insert(std::make_pair(7, 2));
```
