# 第16章 string 类和标准模板库

## 16.1 `string` 类

`string` 是 C++ 标准库提供的字符串类，用于代替传统的 C 风格字符串。

需要包含：

```cpp
#include <string>
```

### 创建 `string` 对象

```cpp
string str;
string str1 = "Hello";
string str2("World");
```

也可以使用已有字符串初始化：

```cpp
string str1 = "Hello";
string str2(str1);
```

---

## 16.2 `string` 的基本操作

### 赋值

```cpp
string str;

str = "Hello";
```

也可以使用：

```cpp
str1 = str2;
```

### 拼接

使用 `+`：

```cpp
string str1 = "Hello";
string str2 = "World";

string str3 = str1 + str2;
```

使用 `+=`：

```cpp
str1 += str2;
```

---

## 16.3 `string` 的输入输出

### 使用 `>>`

```cpp
string name;

cin >> name;
```

遇到空白字符时停止读取。

### 使用 `getline()`

```cpp
string line;

getline(cin, line);
```

可以读取一整行，包括空格。

---

## 16.4 `string` 的比较

`string` 支持字符串之间的比较：

```cpp
string str1 = "apple";
string str2 = "banana";

if (str1 < str2)
{
    // ...
}
```

常用运算符：

```text
==    !=
<
>
<=
>=
```

字符串比较按照字符串的字符顺序进行。

---

## 16.5 `string` 的常用成员函数

### `size()` / `length()`

获取字符串长度：

```cpp
string str = "Hello";

cout << str.size() << endl;
cout << str.length() << endl;
```

两者通常具有相同的效果。

### `empty()`

判断字符串是否为空：

```cpp
if (str.empty())
{
    // 字符串为空
}
```

### `erase()`

删除字符串中的字符。

### `insert()`

在指定位置插入字符或字符串。

### `replace()`

替换字符串中的一部分内容。

### `substr()`

获取字符串的子字符串：

```cpp
string sub = str.substr(2, 3);
```

---

## 16.6 `string` 的字符访问

可以通过下标访问字符串中的字符：

```cpp
string str = "Hello";

cout << str[0] << endl;
```

也可以使用：

```cpp
str.at(0);
```

### `operator[]` 和 `at()`

```text
str[index]   不进行越界检查
str.at(index) 进行越界检查
```

---

## 16.7 `string` 的查找

### `find()`

查找字符串或字符第一次出现的位置：

```cpp
string str = "Hello World";

size_t pos = str.find("World");
```

如果没有找到，返回：

```cpp
string::npos
```

例如：

```cpp
if (str.find("World") != string::npos)
{
    // 找到了
}
```

---

## 16.8 `string` 与 C 风格字符串

C++ 的 `string` 可以与传统的 C 风格字符串进行转换。

### `c_str()`

获取以 `'\0'` 结尾的 C 风格字符串：

```cpp
string str = "Hello";

const char *p = str.c_str();
```

### `data()`

可以获取字符串底层字符数据。

---

## 16.9 `string` 类的优势

与字符数组相比，`string` 可以自动管理字符串存储空间。

传统 C 风格字符串：

```cpp
char str[100];
```

需要程序员自己考虑：

* 数组大小
* 字符串长度
* 字符串复制
* 字符串拼接
* 缓冲区是否足够

而 `string` 提供了更方便的字符串管理机制。

---

# 16.10 智能指针

C++ 标准库提供了智能指针模板，用于自动管理动态分配的内存。

智能指针的核心思想：

> 让对象的生命周期与智能指针对象的生命周期建立联系，从而减少手动 `delete` 的需要。

本章介绍了智能指针的基本思想以及相关模板。

---

## 16.11 `auto_ptr`

`auto_ptr` 是早期 C++ 标准提供的智能指针。

```cpp
auto_ptr<int> p(new int);
```

它能够在生命周期结束时自动释放动态分配的对象。

但是 `auto_ptr` 存在所有权转移等问题，因此后来被更完善的智能指针机制取代。

在现代 C++ 中：

```text
auto_ptr
```

已经被废弃，不应该用于新的代码。

本章学习它的主要价值在于理解早期 C++ 智能指针和所有权管理思想。

---

# 16.12 STL —— 标准模板库

STL（Standard Template Library）是 C++ 标准库的重要组成部分。

STL 的核心思想是：

> 使用模板实现通用的数据结构和算法。

STL 主要由以下几个部分组成：

```text
STL
│
├── 容器（Containers）
├── 迭代器（Iterators）
├── 算法（Algorithms）
├── 函数对象（Function Objects）
└── 适配器等
```

---

# 16.13 泛型编程

泛型编程的核心思想是：

> 编写与具体数据类型无关的通用代码。

例如模板：

```cpp
template <typename T>
T max(T a, T b)
{
    return a > b ? a : b;
}
```

只要类型满足所需的操作，就可以使用这个模板。

STL 大量使用模板实现通用的数据结构和算法。

---

# 16.14 函数模板

函数模板可以让同一个函数适用于不同的数据类型。

```cpp
template <typename T>
void show(T value)
{
    cout << value << endl;
}
```

调用：

```cpp
show(10);
show(3.14);
show("Hello");
```

编译器会根据实际参数推导模板类型。

---

# 16.15 类模板

类模板可以创建与类型无关的通用类。

```cpp
template <typename T>
class Example
{
private:
    T value;

public:
    Example(T v) : value(v) {}
};
```

使用：

```cpp
Example<int> a(10);
Example<double> b(3.14);
```

STL 中的容器就是典型的类模板。

---

# 16.16 容器

容器用于存储和管理一组对象。

常见 STL 容器：

| 容器         | 特点        |
| ---------- | --------- |
| `vector`   | 动态数组      |
| `list`     | 双向链表      |
| `deque`    | 双端队列      |
| `queue`    | 队列        |
| `stack`    | 栈         |
| `set`      | 集合        |
| `multiset` | 允许重复元素的集合 |
| `map`      | 键值对       |
| `multimap` | 允许重复键的键值对 |

不同容器针对不同的数据组织和访问需求。

---

# 16.17 `vector`

`vector` 是 STL 中非常重要的顺序容器。

需要包含：

```cpp
#include <vector>
```

创建：

```cpp
vector<int> numbers;
```

指定初始大小：

```cpp
vector<int> numbers(10);
```

使用初始化值：

```cpp
vector<int> numbers(10, 5);
```

---

## 16.18 `vector` 的常用操作

### `push_back()`

在末尾添加元素：

```cpp
numbers.push_back(10);
```

### `pop_back()`

删除最后一个元素：

```cpp
numbers.pop_back();
```

### `size()`

获取元素数量：

```cpp
numbers.size();
```

### `empty()`

判断容器是否为空：

```cpp
numbers.empty();
```

### `clear()`

删除所有元素：

```cpp
numbers.clear();
```

---

# 16.19 `vector` 的随机访问

`vector` 支持通过下标快速访问元素：

```cpp
vector<int> numbers;

cout << numbers[0] << endl;
```

也可以使用：

```cpp
numbers.at(0);
```

与 `string` 类似：

```text
operator[]    不进行越界检查
at()          进行越界检查
```

---

# 16.20 迭代器

迭代器（Iterator）是 STL 中非常重要的概念。

可以把迭代器理解为：

> 用来访问容器元素的一种对象。

例如：

```cpp
vector<int> numbers = {1, 2, 3, 4, 5};

vector<int>::iterator it;

for (it = numbers.begin(); it != numbers.end(); ++it)
{
    cout << *it << endl;
}
```

---

## 16.21 `begin()` 和 `end()`

容器通常提供：

```cpp
begin()
end()
```

其中：

```text
begin() → 指向第一个元素

end()   → 指向最后一个元素之后的位置
```

因此遍历容器通常写成：

```cpp
for (auto it = container.begin();
     it != container.end();
     ++it)
{
    // ...
}
```

注意：

`end()` **不是最后一个元素**，而是最后一个元素之后的位置。

---

# 16.22 迭代器解引用

迭代器可以使用 `*` 访问它所指向的元素：

```cpp
*it
```

例如：

```cpp
cout << *it << endl;
```

移动迭代器：

```cpp
++it;
```

---

# 16.23 `const_iterator`

如果只需要读取容器中的元素，可以使用 `const_iterator`：

```cpp
vector<int>::const_iterator it;
```

它不能通过迭代器修改元素。

---

# 16.24 STL 算法

STL 提供了大量通用算法。

需要包含：

```cpp
#include <algorithm>
```

常见算法包括：

| 算法                 | 作用         |
| ------------------ | ---------- |
| `sort()`           | 排序         |
| `find()`           | 查找         |
| `copy()`           | 复制         |
| `for_each()`       | 对范围内元素执行操作 |
| `reverse()`        | 反转         |
| `count()`          | 统计指定值出现次数  |
| `replace()`        | 替换元素       |
| `random_shuffle()` | 随机打乱元素     |

---

# 16.25 算法与容器的分离

STL 的一个重要设计思想是：

> **容器负责保存数据，算法负责处理数据。**

例如：

```cpp
vector<int> numbers = {5, 2, 4, 1, 3};

sort(numbers.begin(), numbers.end());
```

这里：

```text
vector
    ↓
负责保存数据

sort()
    ↓
负责处理数据

iterator
    ↓
负责连接容器和算法
```

因此，同一个算法可以应用于不同的容器或数据范围。

---

# 16.26 函数对象

函数对象（Function Object），也叫仿函数（Functor），是可以像函数一样使用的对象。

例如：

```cpp
class Example
{
public:
    void operator()(int value)
    {
        cout << value << endl;
    }
};
```

使用：

```cpp
Example example;

example(10);
```

这里：

```cpp
example(10);
```

实际上调用的是：

```cpp
example.operator()(10);
```

---

# 16.27 函数对象的特点

函数对象相比普通函数具有一个重要优势：

> **对象可以保存状态。**

例如：

```cpp
class Example
{
private:
    int count;

public:
    Example() : count(0) {}

    void operator()(int value)
    {
        ++count;
    }
};
```

因此函数对象既可以像函数一样调用，又可以拥有自己的数据成员。

---

# 16.28 预定义函数对象

C++ 标准库提供了一些常用的函数对象。

例如：

```cpp
plus<>
minus<>
multiplies<>
divides<>
modulus<>
equal_to<>
not_equal_to<>
less<>
greater<>
```

需要包含：

```cpp
#include <functional>
```

这些函数对象可以与 STL 算法配合使用。

---

# 16.29 `for_each()`

`for_each()` 可以对指定范围内的每个元素执行操作。

```cpp
for_each(numbers.begin(),
         numbers.end(),
         function_object);
```

它体现了 STL 的一个重要思想：

> 算法负责遍历，函数对象负责定义具体操作。

---

# 16.30 `algorithm` 与迭代器

STL 算法通常接受一对迭代器：

```cpp
algorithm(begin, end);
```

例如：

```cpp
sort(numbers.begin(), numbers.end());
```

这里的范围表示：

```text
[begin, end)
```

即：

* 包含 `begin`
* 不包含 `end`

---

# 16.31 `pair`

`pair` 用于将两个不同类型的值组合在一起。

需要包含：

```cpp
#include <utility>
```

创建：

```cpp
pair<int, string> person;

person.first = 18;
person.second = "Tom";
```

也可以：

```cpp
pair<int, string> person(18, "Tom");
```

访问：

```cpp
person.first;
person.second;
```

---

# 16.32 `pair` 的用途

`pair` 常用于：

* 将两个相关的数据组合在一起
* 函数返回两个值
* STL 容器中的元素
* `map` 的键值对

例如：

```text
pair<key, value>
```

---

# 16.33 STL 容器、迭代器和算法

三者之间的关系是本章最重要的内容之一：

```text
              算法
               ↑
               │
          通过迭代器访问
               │
               ↓
              容器
```

例如：

```cpp
vector<int> numbers = {5, 3, 1, 4, 2};

sort(numbers.begin(), numbers.end());
```

其中：

```text
vector
    ↓
保存数据

begin() / end()
    ↓
提供迭代器范围

sort()
    ↓
处理范围中的数据
```

---

# 16.34 STL 的设计思想

STL 的重要思想可以概括为：

```text
数据结构
    +
访问方式
    +
处理算法
    =
通用程序组件
```

容器、迭代器和算法彼此独立，又能够组合使用。

这使得代码具有很强的复用性。

---

# 16.35 本章常用头文件

| 头文件            | 主要内容             |
| -------------- | ---------------- |
| `<string>`     | `string`         |
| `<vector>`     | `vector`         |
| `<list>`       | `list`           |
| `<deque>`      | `deque`          |
| `<queue>`      | `queue`          |
| `<stack>`      | `stack`          |
| `<set>`        | `set`、`multiset` |
| `<map>`        | `map`、`multimap` |
| `<algorithm>`  | STL 算法           |
| `<functional>` | 函数对象             |
| `<utility>`    | `pair` 等工具       |
| `<memory>`     | 智能指针等内存管理工具      |

---

# 16.36 常见 STL 容器对比

| 容器         | 主要特点          |
| ---------- | ------------- |
| `vector`   | 连续内存、支持快速随机访问 |
| `list`     | 双向链表、插入删除方便   |
| `deque`    | 双端操作方便        |
| `stack`    | 后进先出（LIFO）    |
| `queue`    | 先进先出（FIFO）    |
| `set`      | 元素唯一          |
| `multiset` | 允许重复元素        |
| `map`      | 键唯一的键值对       |
| `multimap` | 允许重复键         |

---

# 16.37 `vector`、数组和链表

可以从以下角度理解：

```text
数组
    ↓
固定大小
    ↓
随机访问快

vector
    ↓
动态大小
    ↓
随机访问快
    ↓
适合大多数动态数组需求

list
    ↓
链表结构
    ↓
随机访问不方便
    ↓
适合频繁插入、删除的场景
```

---

# 16.38 本章核心知识

第 16 章主要学习 C++ 标准库中的字符串、智能指针以及 STL。

需要重点掌握：

* `string`
* `string` 的字符串操作
* `getline()`
* `find()`
* `substr()`
* `c_str()`
* 智能指针的基本思想
* `auto_ptr`
* 泛型编程
* 函数模板
* 类模板
* STL
* 容器
* `vector`
* 迭代器
* `begin()` / `end()`
* `const_iterator`
* STL 算法
* 函数对象
* `operator()`
* `for_each()`
* `pair`

---

# 16.39 本章核心关系

```text
                    STL
                     │
        ┌────────────┼────────────┐
        │            │            │
        ↓            ↓            ↓
      容器          迭代器        算法
        │            │            │
        │            │            │
        ↓            ↓            ↓
     保存数据      访问数据      处理数据
        │            │            │
        └────────────┼────────────┘
                     │
                     ↓
                通用程序组件
```

---

# 16.40 本章最重要的思想

本章不只是学习几个 STL 类，更重要的是理解 **泛型编程和 STL 的设计思想**。

传统的程序设计往往把：

```text
数据结构 + 数据处理
```

写在一起。

而 STL 尝试将它们分离：

```text
容器
    ↓
负责保存数据

迭代器
    ↓
负责访问数据

算法
    ↓
负责处理数据
```

因此可以将不同的容器、迭代器和算法组合起来使用。

例如：

```cpp
vector<int> numbers = {5, 2, 4, 1, 3};

sort(numbers.begin(), numbers.end());
```

这里不需要自己编写排序算法，也不需要自己编写遍历代码。

只需要提供：

```text
容器 → vector
范围 → begin() ~ end()
算法 → sort()
```

这就是 STL **通用、可复用、组件化**的核心思想。

