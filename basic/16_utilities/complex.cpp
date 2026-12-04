/* demo-meta
{
  "id": "basic.16_utilities.complex",
  "learned": false,
  "title": "complex 复数运算",
  "standard": "c++98",
  "section": "16_utilities",
  "kind": "library",
  "tags": [
    "utilities",
    "complex"
  ],
  "prerequisites": [
    "basic.02_operators.arithmetic"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/numeric/complex.html"
  ],
  "knowledge_points": [
    "实部与虚部",
    "复数加法",
    "conj 共轭",
    "复数乘法"
  ]
}
*/

#include <cassert>
#include <complex>

int main() {
    // 定义 complex<double> 复数对象 a, 用 1.0 和 2.0 直接初始化它.
    // 两个构造参数依次为实部和虚部, 此处表示 1 + 2i.
    std::complex<double> a(1.0, 2.0);
    std::complex<double> b(3.0, 0.0);
    std::complex<double> sum = a + b;
    assert(sum.real() == 4.0 && sum.imag() == 2.0);
    // 共轭把虚部变号, a 与其共轭相乘得到实数 1*1 + 2*2.
    std::complex<double> product = a * std::conj(a);
    assert(product.real() == 5.0 && product.imag() == 0.0);
}
