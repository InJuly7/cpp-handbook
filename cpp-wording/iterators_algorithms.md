# 迭代器, 区间与标准算法

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## 迭代器, 尾后位置, 查找与排序

```cpp
// 列表初始化 vector, 用迭代器指定算法操作的区间.
std::vector<int> container{3, 1, 2};
// begin 指向首元素, end 表示尾后位置; [begin, end) 是半开区间.
// sort 对整个区间升序排序.
std::sort(container.begin(), container.end());
// find 返回首个匹配元素的迭代器; 未找到时返回 end.
auto iterator_1 = std::find(container.begin(), container.end(), 2);
// cbegin 取得只读迭代器, 不能通过它修改元素. C++11 起.
auto iterator_2 = container.cbegin();
// 反向迭代器从最后一个元素开始遍历.
auto iterator_3 = container.rbegin();
// lower_bound 查找第一个不小于给定值的位置, 这里使用已排序区间.
auto iterator_4 = std::lower_bound(container.begin(), container.end(), 2);
```

## 逻辑删除, 物理删除, 输出迭代器与谓词

```cpp
// 定义含有重复值的序列, 用于对照逻辑尾部与容器大小.
std::vector<int> container_1{1, 2, 1, 3};
// remove 将保留元素移到前部, 返回新的逻辑尾部, 不改变容器大小.
auto iterator = std::remove(container_1.begin(), container_1.end(), 1);
// erase 删除逻辑尾部之后的元素, 真正缩小容器.
container_1.erase(iterator, container_1.end());
// unique 压缩相邻重复元素, 不会自动消除所有非相邻重复值.
iterator = std::unique(container_1.begin(), container_1.end());
container_1.erase(iterator, container_1.end());
std::vector<int> container_2;
// back_inserter 是插入迭代器, 将算法的写入转换为尾部插入.
std::copy(container_1.begin(), container_1.end(), std::back_inserter(container_2));
// 谓词返回可作布尔条件的结果, 用于筛选元素.
auto object = [](int parameter) { return parameter % 2 == 0; };
// count_if 统计满足谓词的元素数; accumulate 按初值累加.
auto variable_1 = std::count_if(container_1.begin(), container_1.end(), object);
int variable_2 = std::accumulate(container_1.begin(), container_1.end(), 0);
```
