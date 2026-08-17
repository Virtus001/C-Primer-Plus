# 第7章 函数：C++ 的编程模块

## 7.1 函数基础

函数用于将程序划分为多个相对独立的功能模块。

基本形式：

```cpp
return_type function_name(parameter_list)
{
    // ...
}
```

例如：

```cpp
int add(int a, int b)
{
    return a + b;
}
```

---

## 7.2 函数参数

C++ 默认使用值传递：

```cpp
void show(int x)
{
}
```

调用：

```cpp
int a = 10;
show(a);
```

函数获得的是 `a` 的值副本。

---

## 7.3 值传递

值传递：

```cpp
void change(int x)
{
    x = 100;
}
```

不会直接改变调用者的变量。

```cpp
int a = 10;

change(a);

// a 仍然是 10
```

---

## 7.4 函数与数组

数组可以作为函数参数：

```cpp
void show(int arr[], int size)
{
}
```

也可以写：

```cpp
void show(int * arr, int size)
{
}
```

数组作为参数时，函数通常需要额外传入数组大小。

---

## 7.5 函数与二维数组

二维数组作为参数时，需要指定除第一维之外的维度：

```cpp
void show(int arr[][4], int rows)
{
}
```

也可以：

```cpp
void show(int (*arr)[4], int rows)
{
}
```

---

## 7.6 函数与 C 风格字符串

C 风格字符串通常作为 `char*` 或 `const char*` 参数：

```cpp
void show(const char * str)
{
    std::cout << str;
}
```

---

## 7.7 函数与结构

结构可以按值传递：

```cpp
void show(Person p)
{
}
```

也可以传递地址：

```cpp
void show(const Person * p)
{
}
```

还可以在函数中返回结构对象。

---

## 7.8 函数与 string 对象

可以直接使用 `std::string` 作为参数：

```cpp
void show(const std::string & str)
{
    std::cout << str;
}
```

---

## 7.9 函数与 array 对象

`std::array` 可以作为函数参数：

```cpp
void show(const std::array<int, 5> & arr)
{
}
```

与 C 风格数组相比，`std::array` 包含大小信息。

---

## 7.10 递归

函数调用自身称为递归：

```cpp
void count(int n)
{
    if (n <= 0)
        return;

    count(n - 1);
}
```

递归必须有终止条件，否则会无限调用。

---

## 7.11 递归的基本结构

```text
递归函数
│
├── 基准条件
│
└── 递归调用
        ↓
      更小的问题
        ↓
      最终到达基准条件
```

---

## 7.12 指针与 const

函数参数可以使用：

```cpp
const int * p
```

表示不能通过 `p` 修改所指向的数据。

例如：

```cpp
void show(const int * p)
{
}
```

---

## 7.13 函数指针

函数也有地址，可以使用指针保存函数地址：

```cpp
int add(int a, int b)
{
    return a + b;
}

int (*pf)(int, int) = add;
```

调用：

```cpp
int result = pf(3, 4);
```

---

## 7.14 函数指针的 typedef

可以使用 `typedef` 简化复杂声明：

```cpp
typedef int (*Func)(int, int);
```

然后：

```cpp
Func pf = add;
```

---

## 7.15 函数指针数组

可以创建函数指针数组：

```cpp
int (*funcs[3])(int, int);
```

这样可以保存多个具有相同函数签名的函数。

---

## 7.16 本章核心思想

```text
函数
│
├── 参数
├── 返回值
├── 数组参数
├── 字符串参数
├── 结构参数
├── string 参数
├── array 参数
├── 递归
└── 函数指针
```

重点掌握：

* 函数定义
* 函数原型
* 值传递
* 数组参数
* 二维数组参数
* C 风格字符串参数
* 结构参数
* `string` 参数
* `array` 参数
* `const` 与指针参数
* 递归
* 函数指针
* `typedef`