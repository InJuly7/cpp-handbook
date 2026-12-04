# 工具类型与标准库补充

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## pair, tuple, optional, variant

```cpp
// pair 保存两个值, 通过 first 和 second 访问.
std::pair<int, std::string> object_1 = std::make_pair(1, "cat");
// tuple 保存多个可不同类型的值; get 按编译期索引访问. C++11 起.
auto object_2 = std::make_tuple(1, 0.5, "cat");
int variable_1 = std::get<0>(object_2);
// optional 表达"有值或无值"; value_or 在无值时给出回退值. C++17 起.
std::optional<int> object_3;
int variable_2 = object_3.value_or(3);
// variant 表达若干候选类型之一; 此处初始保存 monostate. C++17 起.
std::variant<std::monostate, int, std::string> object_4;
// 切换当前候选类型; get_if 在类型匹配时返回指针, 否则返回空指针.
object_4 = 7;
int* pointer = std::get_if<int>(&object_4);
```

## 数值范围, 数学函数, 位集合, 随机数与时间

```cpp
// numeric_limits 查询类型可表示范围, 不硬编码平台位数.
int variable_1 = std::numeric_limits<int>::max();
// 浮点 min() 是最小正规正数, 不代表最负值; epsilon() 是 1 附近的间隔.
double variable_2 = std::numeric_limits<double>::epsilon();
// 使用误差容限比较浮点计算结果.
bool variable_3 = std::fabs(std::sqrt(4.0) - 2.0) < 0.000001;
// bitset 是固定位数的位集合; complex 表达复数, valarray 支持逐元素运算.
std::bitset<8> object_1;
std::complex<double> object_2(1.0, 2.0);
std::valarray<int> object_3(3, 4);
// 随机引擎产生序列, 分布将其映射到指定范围. C++11 起.
std::mt19937 object_4(7);
std::uniform_int_distribution<int> object_5(1, 6);
int variable_4 = object_5(object_4);
// duration 表达时长, duration_cast 转换单位. C++11 起.
std::chrono::seconds object_6(2);
auto object_7 = std::chrono::duration_cast<std::chrono::milliseconds>(object_6);
```

## 字符分类, 数值解析, locale, 日期格式化

```cpp
// 定义 char 对象 variable_1, 后面按字符分类函数的输入要求转换.
char variable_1 = 'A';
// 转成 unsigned char 后传给字符分类函数, 满足输入范围要求.
bool variable_2 = std::isdigit(static_cast<unsigned char>(variable_1)) != 0;
// strtol 解析整数前缀, pointer 指向未转换部分; 完整错误处理还须检查 errno 与范围.
char* pointer = 0;
long variable_3 = std::strtol("12rest", &pointer, 10);
// classic locale 表达固定的经典区域设置, 可用于稳定格式化规则.
std::locale object_1 = std::locale::classic();
// tm 保存分解后的日期时间; strftime 按格式字符串写入字符缓冲区.
std::tm object_2 = {};
char array[32] = {};
std::size_t variable_4 = std::strftime(array, sizeof(array), "%Y", &object_2);
```
