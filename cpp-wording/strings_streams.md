# 字符串与输入输出流

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## std::string: 构造, 拼接, 查找, 截取

```cpp
// 构造字符串对象; string 管理自己的字符存储.
std::string object_1 = "cat";
// 追加字符串, 也称字符串拼接.
object_1 += "s";
// 查找子串, 返回首次匹配位置; npos 表示未找到.
std::string::size_type variable_1 = object_1.find("at");
// 从位置 1 起截取两个字符, 得到新字符串.
std::string object_2 = object_1.substr(1, 2);
// 替换指定范围; 再删除指定范围.
object_1.replace(0, 1, "b");
object_1.erase(3);
// 字符串与数值互相转换. C++11 起.
std::string object_3 = std::to_string(12);
int variable_2 = std::stoi(object_3);
```

## 格式化, 解析, 流状态与整行读取

```cpp
// 输出字符串流: 将格式化结果写入内存字符串, 不向终端输出.
std::ostringstream object_1;
// 插入运算符 << 写入; 操纵符控制小数格式与精度.
object_1 << std::fixed << std::setprecision(2) << 1.5;
// str() 取得流中保存的字符串.
std::string object_2 = object_1.str();
// 输入字符串流: 从内存字符串解析数值.
std::istringstream object_3("12 34");
int variable_1 = 0, variable_2 = 0;
// 提取运算符 >> 读取值.
object_3 >> variable_1 >> variable_2;
// 查询失败状态; clear() 清除状态标志, 不会自动替换输入内容或重置读取位置.
bool variable_3 = object_3.fail();
object_3.clear();
// getline 读取一行, 保留行内空格, 丢弃分隔用的换行符.
std::istringstream object_4("hello world\n");
std::string object_5;
std::getline(object_4, object_5);
```
