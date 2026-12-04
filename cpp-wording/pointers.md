# 指针与指向

[返回总目录](../CPP_WORDING.md) · [通用名称约定](naming.md)

## 取地址, 解引用, 空指针

```cpp
// 定义两个 int 对象, 用于说明指针的指向与改换指向.
int variable_1 = 3;
int variable_2 = 5;
// pointer_1 是指向 int 的指针; 用 variable_1 的地址初始化它.
// 也可以说: pointer_1 初始指向对象 variable_1. 指针变量本身也是对象.
int* pointer_1 = &variable_1;
// 解引用 pointer_1, 将它所指向的对象赋值为 7.
*pointer_1 = 7;
// 修改 pointer_1 保存的地址, 使它改为指向 variable_2.
pointer_1 = &variable_2;
// 初始化为空指针, 当前不指向对象; nullptr 是空指针字面量. C++11 起.
int* pointer_2 = nullptr;
```

## 指针与 const 的层次

```cpp
// 定义可变的 int 对象 variable, 分别限定指针和所指对象的访问方式.
int variable = 3;
// 指向 const int 的指针: 可改换指向, 不能通过它修改所指对象.
const int* pointer_1 = &variable;
// const 指针, 也称常量指针: 指向不能改变, 所指对象仍可通过它修改.
int* const pointer_2 = &variable;
// 指向 const int 的 const 指针: 指向不能改变, 也不能通过它修改所指对象.
const int* const pointer_3 = &variable;
// 复制指针值时去掉的是指针本身的顶层 const, 不是所指对象的 const.
int* pointer_4 = pointer_2;
```

## 二级指针, 指针引用, void 指针

```cpp
// 定义两个 int 对象, 用于说明对指针对象本身的访问.
int variable_1 = 3, variable_2 = 5;
int* pointer_1 = &variable_1;
// pointer_2 是二级指针, 也称指向 int 指针的指针; 指向指针对象 pointer_1.
int** pointer_2 = &pointer_1;
// 解引用 pointer_2 得到 pointer_1, 修改其指向.
*pointer_2 = &variable_2;
// reference 是指向 int 的指针的左值引用, 绑定到指针对象 pointer_1.
int*& reference = pointer_1;
// 通过 reference 赋值, 使调用方的 pointer_1 改为指向 variable_1.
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
// pointer_2 指向最后一个元素之后的位置, 称尾后指针; 不能解引用.
int* pointer_2 = array + 3;
// [pointer_1, pointer_2) 是左闭右开的半开区间.
for (int* pointer_3 = pointer_1; pointer_3 != pointer_2; ++pointer_3) {
    // 在数组内逐元素访问; ++pointer_3 移到下一个元素.
    *pointer_3 += 1;
}
```
