# 字符串与输入输出流

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## std::string: 构造, 拼接, 查找, 截取

```cpp
// 定义 std::string 对象 object_1, 用 "cat" 复制初始化它.
std::string object_1 = "cat";
// 对 object_1 使用 +=, 将 "s" 拼接到字符串尾部.
object_1 += "s";
// 调用 object_1.find("at") 查找子串, 用返回值初始化 variable_1.
std::string::size_type variable_1 = object_1.find("at");
// 调用 object_1.substr(1, 2), 用返回的子串初始化 std::string 对象 object_2.
std::string object_2 = object_1.substr(1, 2);
// 调用 object_1.replace(0, 1, "b"), 将指定子串替换为 "b".
object_1.replace(0, 1, "b");
// 调用 object_1.erase(3), 从位置 3 开始删除子串.
object_1.erase(3);
// 调用 to_string 将 12 转为字符串, 初始化 object_3; 调用 stoi 解析 object_3, 初始化 variable_2.
std::string object_3 = std::to_string(12);
int variable_2 = std::stoi(object_3);
```

## 格式化, 解析, 流状态与整行读取

```cpp
// 默认初始化输出字符串流对象 object_1.
std::ostringstream object_1;
// 插入运算符 << 写入; 操纵符控制小数格式与精度.
object_1 << std::fixed << std::setprecision(2) << 1.5;
// 调用 object_1.str(), 用返回的字符串初始化 object_2.
std::string object_2 = object_1.str();
// 定义输入字符串流 object_3, 用 "12 34" 直接初始化它.
std::istringstream object_3("12 34");
int variable_1 = 0, variable_2 = 0;
// 通过提取运算符 >>, 从 object_3 中依次读入 variable_1 和 variable_2.
object_3 >> variable_1 >> variable_2;
// 调用 object_3.fail() 查询流状态, 用返回值初始化 bool 变量 variable_3.
bool variable_3 = object_3.fail();
// 调用 object_3.clear(), 清除流状态标志.
object_3.clear();
// 定义输入字符串流 object_4 和字符串 object_5; 调用 getline 将一行文本读入 object_5.
std::istringstream object_4("hello world\n");
std::string object_5;
std::getline(object_4, object_5);
```
