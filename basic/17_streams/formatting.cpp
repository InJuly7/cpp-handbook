/* demo-meta
{
  "id": "basic.17_streams.formatting",
  "learned": true,
  "title": "流格式控制",
  "standard": "c++98",
  "section": "17_streams",
  "kind": "library",
  "tags": [
    "streams",
    "formatting"
  ],
  "prerequisites": [
    "basic.17_streams.string_stream",
    "basic.09_inheritance.virtual_function"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/io/manip.html",
    "https://en.cppreference.com/w/cpp/locale/locale/classic.html",
    "https://en.cppreference.com/w/cpp/io/ios_base/imbue.html",
    "https://en.cppreference.com/w/cpp/locale/numpunct/decimal_point.html",
    "https://en.cppreference.com/w/cpp/locale/locale/locale.html"
  ],
  "knowledge_points": [
    "hex 与 dec 进制",
    "setfill 与 setw",
    "fixed 与 setprecision",
    "classic locale 与 imbue 设置区域规则",
    "自定义 numpunct 对比小数分隔符",
    "连续写入与 str() 取得格式化结果"
  ]
}
*/

#include <cassert>
#include <sstream>
#include <iomanip>
#include <locale>
#include <string>

// 定义 CommaPunct, 公有继承 std::numpunct<char>, 只修改数字的小数分隔符.
class CommaPunct : public std::numpunct<char> {
protected:
    virtual char do_decimal_point() const {
        return ',';
    }
};

int main() {
    // 同一个数值 1.5, 使用 classic() 的小数点规则, 生成 "1.50".
    std::ostringstream classic_output;
    const std::locale rules_c = std::locale::classic();
    classic_output.imbue(rules_c);
    classic_output << std::fixed << std::setprecision(2) << 1.5;
    assert(classic_output.str() == "1.50");

    // 以 classic() 为基础, 用 CommaPunct 替换数字标点规则, 小数分隔符改成 ','.
    // rules 管理 new 创建的规则对象, 不手动 delete; 不依赖系统安装的地区设置.
    const std::locale rules(std::locale::classic(), new CommaPunct);
    std::ostringstream output;
    // imbue 通过 const std::locale& 接收 rules; 设置一次, 后续写入持续使用它.
    output.imbue(rules);
    // std::hex 改变输出格式, 且设置会持续生效
    // hex 让整数按十六进制写入; str() 取出当前累积的字符串.
    output << std::hex << 255 << ' ';
    assert(output.str() == "ff ");
    output << 255 << ' ';
    assert(output.str() == "ff ff ");
    // 向 output 插入 dec, 修改输出格式, 操纵符 setfill 设置补位字符,  操纵符 setw 只设下一项宽度, 再插入整数 7.
    output << std::dec << std::setfill('0') << std::setw(3) << 7 << ' ';
    assert(output.str() == "ff ff 007 ");
    // fixed: 浮点数用固定小数形式, 精度 2 表示保留两位小数.
    output << std::fixed << std::setprecision(2) << 1.5;
    // rules 决定小数分隔符用 ','
    std::string result = output.str();
    assert(result == "ff ff 007 1,50");

    // 连续 << 追加内容, fixed 和精度设置继续生效; str() 不清空流.
    output << ' ' << 2.5;
    assert(output.str() == "ff ff 007 1,50 2,50");

    // 写入已有字符串时原样保留字符, locale 不会把其中的 '.' 改为 ','.
    std::string text = "1.50";
    output << ' ' << text;
    assert(output.str() == "ff ff 007 1,50 2,50 1.50");
}
