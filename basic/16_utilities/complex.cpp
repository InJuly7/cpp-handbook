/* demo-meta
{
  "id": "basic.16_utilities.complex",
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
    std::complex<double> a(1.0, 2.0);
    std::complex<double> b(3.0, 0.0);
    std::complex<double> sum = a + b;
    assert(sum.real() == 4.0 && sum.imag() == 2.0);
    std::complex<double> product = a * std::conj(a);
    assert(product.real() == 5.0 && product.imag() == 0.0);
}
