# 第4章 复合类型

## 4.1 数组

数组用于存储多个相同类型的数据。

```cpp
int scores[5];
```

数组下标从 `0` 开始：

```text
scores[0]
scores[1]
scores[2]
scores[3]
scores[4]
```

初始化：

```cpp
int scores[5] = {1, 2, 3, 4, 5};
```

可以省略数组大小：

```cpp
int scores[] = {1, 2, 3, 4, 5};
```

---

## 4.2 C 风格字符串

C 风格字符串本质上是以空字符 `'\0'` 结尾的 `char` 数组。

```cpp
char name[] = "Tom";
```

实际存储：

```text
T
o
m
\0
```

因此数组至少需要能够容纳字符串字符以及结尾的 `'\0'`。

---

## 4.3 C 风格字符串的输入

可以使用：

```cpp
char name[20];

std::cin >> name;
```

`cin >>` 读取字符串时遇到空白字符会停止。

---

## 4.4 string 类

C++ 提供 `std::string`：

```cpp
#include <string>

std::string name = "Tom";
```

与 C 风格字符串相比，`string` 更容易进行字符串操作。

例如：

```cpp
std::string a = "Hello";
std::string b = "World";

std::string c = a + " " + b;
```

---

## 4.5 结构

结构可以将不同类型的数据组合起来：

```cpp
struct Person
{
    std::string name;
    int age;
};
```

创建对象：

```cpp
Person person;
```

访问成员：

```cpp
person.name;
person.age;
```

初始化：

```cpp
Person person = {"Tom", 18};
```

---

## 4.6 共用体

共用体 `union` 的多个成员共享同一块内存。

```cpp
union Data
{
    int i;
    double d;
    char c;
};
```

同一时刻通常只使用其中一个成员。

---

## 4.7 枚举

枚举用于定义一组命名整数常量：

```cpp
enum Color
{
    RED,
    GREEN,
    BLUE
};
```

可以：

```cpp
Color color = RED;
```

C++11 还提供作用域枚举：

```cpp
enum class Color
{
    RED,
    GREEN,
    BLUE
};
```

使用：

```cpp
Color color = Color::RED;
```

---

## 4.8 指针

指针变量保存对象的地址。

```cpp
int value = 10;
int * p = &value;
```

其中：

```text
&value
↓
取得 value 的地址

p
↓
保存地址

*p
↓
访问 p 指向的对象
```

例如：

```cpp
*p = 20;
```

会修改 `value`。

---

## 4.9 地址运算符和解引用运算符

```cpp
&
```

用于取得地址。

```cpp
*
```

用于解引用指针。

例如：

```cpp
int x = 10;
int * p = &x;

std::cout << *p;
```

---

## 4.10 动态内存

使用 `new` 在自由存储区动态分配内存：

```cpp
int * p = new int;
```

也可以初始化：

```cpp
int * p = new int(10);
```

释放：

```cpp
delete p;
```

数组：

```cpp
int * p = new int[10];

delete[] p;
```

必须匹配：

```text
new       → delete
new[]     → delete[]
```

---

## 4.11 指针与数组

数组名在很多表达式中可以转换为指向第一个元素的指针：

```cpp
int a[5];

int * p = a;
```

因此：

```cpp
a[0]
```

与：

```cpp
*p
```

可以表示同一个元素。

---

## 4.12 指针运算

如果：

```cpp
int * p;
```

执行：

```cpp
p++;
```

指针会移动到下一个 `int` 元素，而不是简单增加一个字节。

---

## 4.13 const 与指针

指向常量的指针：

```cpp
const int * p;
```

不能通过 `p` 修改所指向的值。

常量指针：

```cpp
int * const p = &x;
```

不能修改 `p` 保存的地址。

两者结合：

```cpp
const int * const p = &x;
```

既不能通过 `p` 修改对象，也不能修改 `p` 本身保存的地址。

---

## 4.14 类型组合

C++ 可以组合：

```text
数组
指针
结构
字符串
枚举
共用体
```

例如：

```cpp
Person people[10];
Person * p = people;
```

复杂的数据结构可以通过这些基础类型组合构建。

---

## 4.15 本章核心思想

```text
复合类型
│
├── 数组
├── C 风格字符串
├── string
├── 结构
├── 共用体
├── 枚举
└── 指针
```

重点掌握：

* 数组
* C 风格字符串
* `std::string`
* 结构
* 共用体
* 枚举
* 指针
* 地址和解引用
* 动态内存
* `new` / `delete`
* `new[]` / `delete[]`
* 指针与数组
* 指针运算
* `const` 与指针