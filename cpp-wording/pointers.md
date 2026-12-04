# 指针与指向

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## 取地址, 解引用, 空指针

```cpp
// 定义两个 int 变量 variable_1 和 variable_2, 分别用 3 和 5 初始化.
int variable_1 = 3;
int variable_2 = 5;
// pointer_1 是指向 int 的指针; 用 variable_1 的地址初始化它.
// 也可以读作: 定义指向 int 的指针 pointer_1, 初始指向 variable_1.
int* pointer_1 = &variable_1;
// 解引用 pointer_1, 将它所指向的对象赋值为 7.
*pointer_1 = 7;
// 修改 pointer_1 保存的地址, 使它改为指向 variable_2.
pointer_1 = &variable_2;
// 定义指向 int 的指针 pointer_2, 用空指针字面量 nullptr 初始化它.
int* pointer_2 = nullptr;
```

## 指针与 const 的层次

```cpp
// 定义 int 变量 variable, 用 3 初始化它.
int variable = 3;
// 定义指向 const int 的指针 pointer_1, 用 variable 的地址初始化它.
const int* pointer_1 = &variable;
// 定义指向 int 的 const 指针 pointer_2, 用 variable 的地址初始化它.
int* const pointer_2 = &variable;
// 定义指向 const int 的 const 指针 pointer_3, 用 variable 的地址初始化它.
const int* const pointer_3 = &variable;
// 定义指向 int 的指针 pointer_4, 用 pointer_2 的指针值初始化它.
int* pointer_4 = pointer_2;
```

## 二级指针, 指针引用, void 指针

```cpp
// 定义两个 int 变量 variable_1 和 variable_2, 分别用 3 和 5 初始化.
int variable_1 = 3, variable_2 = 5;
int* pointer_1 = &variable_1;
// pointer_2 是二级指针, 也称指向 int 指针的指针; 指向指针对象 pointer_1.
int** pointer_2 = &pointer_1;
// 解引用 pointer_2 得到 pointer_1, 修改其指向.
*pointer_2 = &variable_2;
// reference 是指向 int 的指针的左值引用, 绑定到指针对象 pointer_1.
int*& reference = pointer_1;
// 通过引用 reference, 将 variable_1 的地址赋给 pointer_1.
reference = &variable_1;
// 将对象指针转换为 void*, 再恢复原来的指针类型.
void* pointer_3 = pointer_1;
int* pointer_4 = static_cast<int*>(pointer_3);
```

## 数组内指针运算与尾后指针

```cpp
// 定义含三个 int 元素的数组 array.
int array[] = {1, 2, 3};
// 数组表达式转换为指向首元素的指针, 常称数组退化为指针.
int* pointer_1 = array;
// 定义尾后指针 pointer_2, 用 array + 3 初始化它.
int* pointer_2 = array + 3;
// 用 for 循环遍历半开区间 [pointer_1, pointer_2).
for (int* pointer_3 = pointer_1; pointer_3 != pointer_2; ++pointer_3) {
    // 解引用 pointer_3, 对所指元素执行加 1 的复合赋值.
    *pointer_3 += 1;
}
```
