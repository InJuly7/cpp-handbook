# 迭代器, 区间与标准算法

[返回总目录](../CPP_WORDING.md) | [通用名称约定](naming.md)

## 迭代器, 尾后位置, 查找与排序

```cpp
// 定义 vector<int> 对象 container, 用 {3, 1, 2} 直接列表初始化它.
std::vector<int> container{3, 1, 2};
// 以 container.begin() 和 container.end() 作为表示半开区间的两个实参.
// 调用 std::sort 对这个区间进行排序.
std::sort(container.begin(), container.end());
// 调用 std::find 查找值 2, 用返回值初始化迭代器 iterator_1.
auto iterator_1 = std::find(container.begin(), container.end(), 2);
// 调用 container.cbegin(), 初始化 const_iterator 类型的迭代器 iterator_2.
auto iterator_2 = container.cbegin();
// 调用 container.rbegin(), 初始化反向迭代器 iterator_3.
auto iterator_3 = container.rbegin();
// 对指定区间调用 std::lower_bound 查找值 2 的下界, 用返回值初始化 iterator_4.
auto iterator_4 = std::lower_bound(container.begin(), container.end(), 2);
```

## 非成员函数 cbegin 与 crbegin

```cpp
int array[] = {2, 4, 6};
// 调用 std::cbegin(array), 用返回的 const int* 初始化 iterator_1.
auto iterator_1 = std::cbegin(array);
// 调用 std::crbegin(array), 用返回的只读反向迭代器初始化 iterator_2.
auto iterator_2 = std::crbegin(array);
```

## remove, erase, unique, 输出迭代器与谓词

```cpp
// 定义 vector<int> 对象 container_1, 用 {1, 2, 1, 3} 直接列表初始化它.
std::vector<int> container_1{1, 2, 1, 3};
// 对指定区间调用 std::remove 移除值 1, 用返回的逻辑尾迭代器初始化 iterator.
auto iterator = std::remove(container_1.begin(), container_1.end(), 1);
// 调用 container_1.erase, 删除半开区间 [iterator, container_1.end()) 中的元素.
container_1.erase(iterator, container_1.end());
// 对指定区间调用 std::unique 去除相邻重复值, 将返回的逻辑尾迭代器赋给 iterator.
iterator = std::unique(container_1.begin(), container_1.end());
container_1.erase(iterator, container_1.end());
std::vector<int> container_2;
// 调用 std::copy, 将源区间复制到由 std::back_inserter(container_2) 指定的插入位置.
std::copy(container_1.begin(), container_1.end(), std::back_inserter(container_2));
// 用判断 parameter 是否为偶数的 Lambda 谓词初始化 object.
auto object = [](int parameter) { return parameter % 2 == 0; };
// 调用 count_if, 传入区间和谓词 object, 用返回值初始化 variable_1.
auto variable_1 = std::count_if(container_1.begin(), container_1.end(), object);
// 调用 accumulate, 传入区间和初值 0, 用返回值初始化 variable_2.
int variable_2 = std::accumulate(container_1.begin(), container_1.end(), 0);
```

## 函数适配器与查找

```cpp
std::greater<int> object_1;
// 调用 std::bind2nd, 将 2 绑定到 object_1 的第二个形参, 用返回的函数对象初始化 object_2.
std::binder2nd<std::greater<int> > object_2 = std::bind2nd(object_1, 2);
// 调用 std::find_if, 传入区间 [first, last) 和一元谓词 object_2, 用返回值初始化 iterator.
int* iterator = std::find_if(first, last, object_2);
```
