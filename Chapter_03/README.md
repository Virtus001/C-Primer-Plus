# 第3章 处理数据

## 3.1 简单变量

变量用于保存程序运行过程中需要处理的数据。

声明：

```cpp
int number;
double price;
char letter;
bool flag;
```

声明并初始化：

```cpp
int number = 10;
double price = 3.14;
```

---

## 3.2 基本数据类型

C++ 常见基本类型：

```text
整型
├── short
├── int
├── long
└── long long

字符型
└── char

浮点型
├── float
├── double
└── long double

布尔型
└── bool
```

---

## 3.3 整型

常见整型：

```cpp
short
int
long
long long
```

整型用于表示整数。

可以使用不同进制表示整数：

```cpp
int a = 10;      // 十进制
int b = 012;     // 八进制
int c = 0xA;     // 十六进制
```

C++11 还支持二进制字面量：

```cpp
int d = 0b1010;
```

---

## 3.4 无符号类型

可以使用 `unsigned`：

```cpp
unsigned int x;
```

无符号整数不能表示负数，因此可以将更多位用于表示正数。

---

## 3.5 字符类型

字符使用单引号：

```cpp
char ch = 'A';
```

字符实际上对应一个整数编码值。

可以进行字符和整数之间的转换：

```cpp
char ch = 'A';
int value = ch;
```

---

## 3.6 转义字符

常见转义字符：

```text
\n  换行
\t  制表
\\  反斜杠
\'  单引号
\"  双引号
\a  响铃
\b  退格
```

例如：

```cpp
std::cout << "Hello\nWorld";
```

---

## 3.7 const

使用 `const` 定义常量：

```cpp
const int DAYS = 7;
```

初始化之后不能再修改：

```cpp
DAYS = 8;  // 错误
```

`const` 可以避免不应该改变的数据被意外修改。

---

## 3.8 浮点数

常见浮点类型：

```cpp
float
double
long double
```

例如：

```cpp
double price = 19.99;
```

浮点数用于表示带小数的数据。

---

## 3.9 浮点数的精度

浮点数通常不能精确表示所有十进制小数。

因此：

```cpp
0.1 + 0.2
```

在计算机内部可能并不严格等于数学意义上的 `0.3`。

进行浮点数比较时需要注意精度问题。

---

## 3.10 类型转换

可以显式进行类型转换：

```cpp
int a = 10;
double b = static_cast<double>(a);
```

C++ 推荐使用：

```cpp
static_cast<type>(expression)
```

---

## 3.11 算术运算符

常见算术运算符：

```text
+   加
-   减
*   乘
/   除
%   求余
```

例如：

```cpp
int a = 10;
int b = 3;

a + b;
a - b;
a * b;
a / b;
a % b;
```

---

## 3.12 整数除法

两个整数相除时，结果仍然是整数：

```cpp
int a = 5;
int b = 2;

int c = a / b;  // 2
```

如果希望得到浮点结果：

```cpp
double c = static_cast<double>(a) / b;
```

---

## 3.13 运算符优先级

表达式：

```cpp
a + b * c
```

会先计算乘法，再计算加法。

可以使用括号明确运算顺序：

```cpp
(a + b) * c
```

---

## 3.14 自增和自减

```cpp
++x;
x++;
--x;
x--;
```

前置与后置的区别主要体现在表达式求值时返回值的不同。

---

## 3.15 本章核心思想

```text
数据
│
├── 整型
├── 字符型
├── 布尔型
└── 浮点型
```

重点掌握：

* 基本数据类型
* 整型
* 无符号类型
* 字符
* 转义字符
* `const`
* 浮点数
* 类型转换
* 算术运算符
* 整数除法
* 运算符优先级
* 自增和自减