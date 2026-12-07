/* demo-meta
{
  "id": "basic.17_streams.string_stream",
  "learned": true,
  "title": "字符串流的格式化与解析",
  "standard": "c++98",
  "section": "17_streams",
  "kind": "library",
  "tags": [
    "streams",
    "string_stream"
  ],
  "prerequisites": [
    "basic.13_strings.string_operations"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/io/basic_stringstream.html"
  ],
  "knowledge_points": [
    "ostringstream 写入",
    "str() 取得字符串",
    "istringstream 解析",
    ">> 提取多个值"
  ]
}
*/

#include <cassert>
#include <sstream>
#include <string>

int main() {
    // 定义输出字符串流对象 output, 对它进行默认初始化.
    std::ostringstream output;
    // ostringstream 把格式化结果写入字符串, str() 取出结果.
    output << "count=" << 3;
    assert(output.str() == "count=3");
    // 定义输入字符串流对象 input, 用 "12 3.5" 直接初始化它.
    std::istringstream input("12 3.5");
    int count = 0;
    double price = 0.0;
    // istringstream 从已有字符串解析, 连续 >> 按目标变量类型提取值.
    // 默认以空格, \t \n 分割
    input >> count >> price;
    // 检查输入流是否发生读取失败
    assert(!input.fail() && count == 12 && price == 3.5);

    std::istringstream input_(" hello   world\ncpp");
    std::string a, b, c;
    input_ >> a >> b >> c;
    assert(!input_.fail() && a == "hello" && b == "world" && c == "cpp");
}
