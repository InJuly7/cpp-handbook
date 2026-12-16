# 工具类型与标准库补充

[返回总目录](../CPP_WORDING.md) | [通用名称约定](naming.md)

## pair, tuple, optional, variant

```cpp
// 定义 pair<int, std::string> 对象 object_1, 用 make_pair(1, "cat") 初始化它.
std::pair<int, std::string> object_1 = std::make_pair(1, "cat");
// 调用 make_tuple(1, 0.5, "cat"), 用返回的 tuple 对象初始化 object_2.
auto object_2 = std::make_tuple(1, 0.5, "cat");
// 调用 get<0> 访问 tuple 的第 0 项, 用返回值初始化 int 变量 variable_1.
int variable_1 = std::get<0>(object_2);
// 默认初始化 optional<int> 对象 object_3; 调用 value_or(3), 用返回值初始化 variable_2.
std::optional<int> object_3;
int variable_2 = object_3.value_or(3);
// 调用 object_3 的 emplace, 传入实参 3.
object_3.emplace(3);
// 调用 has_value() 查询 object_3 是否有值, 有值时解引用 object_3 并与 3 比较.
assert(object_3.has_value() && *object_3 == 3);
// 调用 object_3 的 reset, 再检查 object_3 是否等于 std::nullopt.
object_3.reset();
assert(object_3 == std::nullopt);
// 定义候选类型为 monostate, int 和 std::string 的 variant 对象 object_4.
std::variant<std::monostate, int, std::string> object_4;
// 将 7 赋给 object_4, 再用 get_if<int> 取得 int 候选值的指针, 初始化 pointer.
object_4 = 7;
int* pointer = std::get_if<int>(&object_4);
```

## 数值范围, 数学函数, 位集合, 随机数与时间

```cpp
// 调用 numeric_limits<int>::max() 查询 int 的最大值, 初始化 variable_1.
int variable_1 = std::numeric_limits<int>::max();
// 调用 numeric_limits<double>::epsilon(), 用返回值初始化 double 变量 variable_2.
double variable_2 = std::numeric_limits<double>::epsilon();
// 用 fabs 计算 sqrt(4.0) 与 2.0 的差的绝对值, 再与 0.000001 比较.
bool variable_3 = std::fabs(std::sqrt(4.0) - 2.0) < 0.000001;
// 分别定义 8 位的 bitset 对象 object_1, complex<double> 对象 object_2 和 valarray<int> 对象 object_3.
std::bitset<8> object_1;
std::complex<double> object_2(1.0, 2.0);
std::valarray<int> object_3(3, 4);
// 用种子 7 初始化 mt19937 随机引擎 object_4; 用 1 和 6 初始化整数均匀分布 object_5.
std::mt19937 object_4(7);
std::uniform_int_distribution<int> object_5(1, 6);
// 调用分布对象 object_5, 传入随机引擎 object_4, 用返回值初始化 variable_4.
int variable_4 = object_5(object_4);
// 定义 seconds 时长对象 object_6, 用 2 初始化它; 用 duration_cast 转换为 milliseconds.
std::chrono::seconds object_6(2);
auto object_7 = std::chrono::duration_cast<std::chrono::milliseconds>(object_6);
// 引入命名空间 std::chrono_literals 中的时长字面量运算符.
using namespace std::chrono_literals;
// 将时长字面量 1h, 30s 和 250ms 相加, 用结果初始化 object_8.
constexpr auto object_8 = 1h + 30s + 250ms;
```

## 字符分类, 数值解析, locale, 日期格式化

```cpp
// 定义 char 变量 variable_1, 用字符字面量 'A' 初始化它.
char variable_1 = 'A';
// 将 variable_1 显式转换为 unsigned char 后传给 isdigit, 将返回值与 0 比较.
bool variable_2 = std::isdigit(static_cast<unsigned char>(variable_1)) != 0;
// 定义 char 指针 pointer, 将其地址作为 strtol 的第二个实参, 以 10 为基数解析字符串.
char* pointer = 0;
long variable_3 = std::strtol("12rest", &pointer, 10);
// 调用 locale::classic(), 用返回值初始化 locale 对象 object_1.
std::locale object_1 = std::locale::classic();
// tm 保存分解后的日期时间; strftime 按格式字符串写入字符缓冲区.
std::tm object_2 = {};
char array[32] = {};
std::size_t variable_4 = std::strftime(array, sizeof(array), "%Y", &object_2);
```
