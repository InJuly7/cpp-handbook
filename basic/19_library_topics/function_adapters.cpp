/* demo-meta
{
  "id": "basic.19_library_topics.function_adapters",
  "learned": true,
  "title": "C++98 函数适配器",
  "standard": "c++98",
  "section": "19_library_topics",
  "kind": "library",
  "tags": [
    "library_topics",
    "function_adapters"
  ],
  "prerequisites": [
    "basic.15_algorithms.functor_transform",
    "basic.15_algorithms.find_count"
  ],
  "references": [
    "https://en.cppreference.com/w/cpp/utility/functional/bind12.html"
  ],
  "knowledge_points": [
    "greater 比较函数对象与二元谓词",
    "bind1st 与 bind2nd 绑定参数, 得到一元谓词",
    "用函数返回值作为绑定值",
    "find_if 逐个调用谓词"
  ]
}
*/

#include <cassert>
#include <algorithm>
#include <functional>

int get_limit() { return 3; }

int main() {
    // 谓词(Predicate)就是用于判断条件是否成立的可调用对象,返回结果可以作为布尔值使用.
    // 用真或假表示条件是否成立. 二元谓词接收两个实参.
    // 定义比较对象 compare, compare(a, b) 判断 a > b.
    std::greater<int> compare;
    assert(!compare(3, 5));
    assert(!compare(3, 3));
    assert(compare(7, 2));
    assert(std::greater<int>()(5, 2));

    // 适配器固定 compare 的一个参数, 返回只接收一个实参的一元谓词.
    // bind1st 固定第一个参数, predicate_1st(x) 调用 compare(2, x).
    const std::binder1st<std::greater<int> > predicate_1st = std::bind1st(compare, 2);
    // bind2nd 固定第二个参数. 创建时调用 get_limit(), 保存返回的 3.
    const std::binder2nd<std::greater<int> > predicate_2nd = std::bind2nd(compare, get_limit());
    assert(!predicate_1st(3)); // 2 > 3 为假.
    assert(predicate_2nd(4));  // 4 > 3 为真.

    int values[] = {1, 3, 5};
    // find_if 逐个调用 predicate_2nd, 返回第一个使谓词为真的元素的位置.
    int* found = std::find_if(values, values + 3, predicate_2nd);
    assert(found == values + 2 && *found == 5);
}
