# 容器与元素操作

[返回总目录](../CPP_WORDING.md) | [通用名称约定](naming.md)

## 序列容器, 关联容器, 容器适配器

```cpp
// 定义元素类型为 int 的 std::vector 动态数组 container_1.
std::vector<int> container_1;
// 分别定义元素类型为 int 的双端队列 container_2 和双向链表 container_3.
std::deque<int> container_2;
std::list<int> container_3;
// 定义含 3 个 int 元素的 std::array 容器 container_4, 用列表初始化它.
std::array<int, 3> container_4 = {{1, 2, 3}};
// 定义 int 有序集合 container_5, 以及键为 int, 映射值为 std::string 的 map 容器 container_6.
std::set<int> container_5;
std::map<int, std::string> container_6;
// 分别定义 int 的 multiset 容器 container_7, 以及键和值均为 int 的 unordered_map 容器 container_8.
std::multiset<int> container_7;
std::unordered_map<int, int> container_8;
// stack, queue, priority_queue 是容器适配器.
// 分别定义 int 元素的栈 container_9, 队列 container_10 和优先队列 container_11.
std::stack<int> container_9;
std::queue<int> container_10;
std::priority_queue<int> container_11;
```

## 插入, 置入, 删除, 容量, 键值访问

```cpp
// 默认初始化 std::vector<int> 对象 container_1.
std::vector<int> container_1;
// 在尾部插入元素.
container_1.push_back(3);
// 在尾部原位构造元素, 转发元素构造实参. C++11 起.
container_1.emplace_back(5);
// 调用 container_1.reserve(10), 请求预留 10 个元素的容量.
container_1.reserve(10);
// 调用 container_1.pop_back(), 删除尾部元素.
container_1.pop_back();
std::map<int, int> container_2;
// 用下标表达式 container_2[7] 按键访问映射值, 对它执行加 1 的复合赋值.
container_2[7] += 1;
// 用 make_pair(7, 2) 构造键值对, 传给 container_2.insert, 用返回值初始化 pair 对象 object.
std::pair<std::map<int, int>::iterator, bool> object = container_2.insert(std::make_pair(7, 2));
```

## 分段构造键值对

```cpp
std::map<int, std::string> container;
// 用 piecewise_construct 分别传入键和值的构造实参组, 用 emplace 的结果初始化 object.
auto object = container.emplace(std::piecewise_construct, std::forward_as_tuple(7), std::forward_as_tuple(3, 'x'));
```
