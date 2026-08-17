# 第2章 C++ 基础

## 2.1 C++ 程序的基本元素

C++ 程序由各种语句、表达式、变量、函数等组成。

一个简单程序：

```cpp
#include <iostream>

int main()
{
    int carrots;

    carrots = 25;

    std::cout << carrots << std::endl;

    return 0;
}
```

---

## 2.2 变量

变量用于保存数据。

声明变量：

```cpp
int carrots;
double price;
char ch;
```

也可以声明时初始化：

```cpp
int carrots = 25;
double price = 3.14;
char ch = 'A';
```

---

## 2.3 赋值语句

使用 `=` 给变量赋值：

```cpp
int x;

x = 10;
```

注意：

```text
=
↓
赋值

==
↓
相等比较
```

---

## 2.4 输入

使用 `std::cin` 从标准输入读取数据：

```cpp
int age;

std::cin >> age;
```

连续输入：

```cpp
int a;
int b;

std::cin >> a >> b;
```

---

## 2.5 输出

使用 `std::cout`：

```cpp
std::cout << "Hello";
std::cout << value;
```

可以连续输出：

```cpp
std::cout << "value = " << value << std::endl;
```

---

## 2.6 函数

函数是一组完成特定任务的代码。

例如：

```cpp
void show()
{
    std::cout << "Hello" << std::endl;
}
```

调用：

```cpp
show();
```

带参数的函数：

```cpp
void show(int n)
{
    std::cout << n << std::endl;
}
```

---

## 2.7 函数原型

如果函数定义在调用之后，需要提前声明函数原型：

```cpp
void show(int);
```

然后：

```cpp
int main()
{
    show(10);
}

void show(int n)
{
    std::cout << n << std::endl;
}
```

函数原型告诉编译器：

```text
函数名
参数类型
返回类型
```

---

## 2.8 返回值

函数可以返回数据：

```cpp
int add(int a, int b)
{
    return a + b;
}
```

调用：

```cpp
int result = add(3, 4);
```

---

## 2.9 C++ 语句

常见语句包括：

```text
声明语句
表达式语句
赋值语句
函数调用语句
返回语句
控制语句
```

例如：

```cpp
int x = 10;
x = x + 1;
std::cout << x;
return 0;
```

---

## 2.10 代码块

使用 `{}` 表示代码块：

```cpp
{
    int x = 10;
    std::cout << x;
}
```

代码块形成作用域。

---

## 2.11 using 声明

可以使用 `using` 简化名称：

```cpp
using std::cout;
using std::endl;
```

之后可以写：

```cpp
cout << "Hello" << endl;
```

---

## 2.12 名称空间

标准库中的很多名称位于 `std` 名称空间：

```cpp
std::cout
std::cin
std::endl
```

可以通过作用域解析运算符：

```cpp
::
```

访问名称空间中的成员。

---

## 2.13 本章核心思想

第 2 章主要掌握编写简单 C++ 程序所需的基本语法：

```text
程序
│
├── 变量
├── 输入
├── 输出
├── 语句
├── 表达式
├── 函数
├── 函数原型
└── 名称空间
```

重点掌握：

* 变量声明与初始化
* 赋值
* `cin`
* `cout`
* 函数
* 函数参数
* 函数返回值
* 函数原型
* 代码块
* `using`
* `std::`