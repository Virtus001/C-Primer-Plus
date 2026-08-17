# 第17章 输入、输出和文件

## 17.1 C++ 的输入和输出

C++ 的输入输出建立在**流（stream）**的概念之上。

* 输入流：数据从外部流向程序
* 输出流：数据从程序流向外部
* 标准输入：`std::cin`
* 标准输出：`std::cout`
* 标准错误输出：`std::cerr`
* 标准日志输出：`std::clog`

### 常用头文件

```cpp
#include <iostream>
#include <fstream>
```

* `<iostream>`：标准输入输出流
* `<fstream>`：文件输入输出流

---

## 17.2 `iostream` 类体系

常用的输入输出类：

| 类          | 作用        |
| ---------- | --------- |
| `istream`  | 输入流       |
| `ostream`  | 输出流       |
| `iostream` | 同时支持输入和输出 |
| `ifstream` | 文件输入流     |
| `ofstream` | 文件输出流     |
| `fstream`  | 文件输入输出流   |

标准流对象：

| 对象     | 类型        | 作用     |
| ------ | --------- | ------ |
| `cin`  | `istream` | 标准输入   |
| `cout` | `ostream` | 标准输出   |
| `cerr` | `ostream` | 标准错误输出 |
| `clog` | `ostream` | 标准日志输出 |

---

## 17.3 输出格式化

### 插入运算符 `<<`

使用 `<<` 将数据写入输出流：

```cpp
cout << "Hello";
cout << 123;
```

多个数据可以连续输出：

```cpp
cout << "Name: " << name << endl;
```

### `endl`

`endl`：

1. 输出换行符
2. 刷新输出缓冲区

```cpp
cout << "Hello" << endl;
```

---

## 17.4 输入格式化

### 提取运算符 `>>`

使用 `>>` 从输入流读取数据：

```cpp
int number;
cin >> number;
```

可以连续读取：

```cpp
cin >> name >> age;
```

### `>>` 的特点

使用 `>>` 读取字符串时，遇到空白字符会停止：

```cpp
string name;
cin >> name;
```

如果输入：

```text
John Smith
```

只能读取到：

```text
John
```

---

## 17.5 `getline()`

`getline()` 用于读取一整行文本。

```cpp
string line;
getline(cin, line);
```

与 `operator>>` 的区别：

```text
>>          遇到空白字符停止
getline()   读取到换行符为止
```

例如：

```cpp
string name;

getline(cin, name);
```

可以读取：

```text
John Smith
```

---

## 17.6 输入流的状态

输入操作可能失败，例如：

* 用户输入的数据类型不正确
* 到达文件末尾
* 发生输入错误

流对象会通过状态标志记录当前状态。

### 常见状态

| 状态       | 含义           |
| -------- | ------------ |
| `good()` | 流状态正常        |
| `eof()`  | 到达文件末尾       |
| `fail()` | 操作失败，但流仍可能恢复 |
| `bad()`  | 发生严重的输入输出错误  |

例如：

```cpp
if (cin.fail())
{
    // 输入失败
}
```

---

## 17.7 清除输入错误

当输入失败后，可以使用：

```cpp
cin.clear();
```

恢复流的状态。

但是 `clear()` **只负责清除错误状态，不会删除输入缓冲区中已经存在的错误数据**。

因此通常需要配合忽略输入：

```cpp
cin.clear();
cin.ignore(10000, '\n');
```

---

## 17.8 文件输入输出

C++ 使用 `<fstream>` 提供文件输入输出功能。

主要使用三个类：

```cpp
ifstream
ofstream
fstream
```

### `ofstream`

用于向文件写入数据。

```cpp
ofstream fout;

fout.open("data.txt");
fout << "Hello";
fout.close();
```

### `ifstream`

用于从文件读取数据。

```cpp
ifstream fin;

fin.open("data.txt");

string data;
fin >> data;

fin.close();
```

### `fstream`

同时支持文件输入和输出。

```cpp
fstream file;

file.open("data.txt");
```

---

## 17.9 打开文件

可以使用构造函数打开文件：

```cpp
ifstream fin("data.txt");
```

也可以先创建流对象，再使用 `open()`：

```cpp
ifstream fin;

fin.open("data.txt");
```

对于输出文件：

```cpp
ofstream fout("data.txt");
```

---

## 17.10 检查文件是否成功打开

打开文件后应该检查流的状态：

```cpp
ifstream fin("data.txt");

if (!fin)
{
    cout << "File open failed." << endl;
}
```

也可以使用：

```cpp
if (fin.is_open())
{
    // 文件成功打开
}
```

### `is_open()`

判断文件当前是否成功打开。

```cpp
if (fin.is_open())
{
    // ...
}
```

---

## 17.11 关闭文件

使用：

```cpp
file.close();
```

关闭文件。

例如：

```cpp
ifstream fin("data.txt");

// 使用文件

fin.close();
```

文件流对象销毁时也会自动关闭文件，但显式调用 `close()` 可以明确表达程序意图。

---

## 17.12 文本文件输入

可以像读取标准输入一样读取文本文件。

### 使用 `>>`

```cpp
ifstream fin("data.txt");

int number;

while (fin >> number)
{
    cout << number << endl;
}
```

这种方式会在读取失败或到达文件末尾时停止。

### 使用 `getline()`

```cpp
string line;

while (getline(fin, line))
{
    cout << line << endl;
}
```

适合按行读取文本文件。

---

## 17.13 文件输出

使用 `ofstream` 向文件写入数据：

```cpp
ofstream fout("data.txt");

fout << "Hello" << endl;
fout << 123 << endl;
```

默认情况下，使用 `ofstream` 打开文件通常会创建文件；如果文件已经存在，默认打开方式可能会覆盖原有内容。

---

## 17.14 文件打开模式

打开文件时可以指定模式。

常见模式：

| 模式            | 含义            |
| ------------- | ------------- |
| `ios::in`     | 以输入方式打开       |
| `ios::out`    | 以输出方式打开       |
| `ios::app`    | 每次写入都追加到文件末尾  |
| `ios::ate`    | 打开文件后将位置移动到末尾 |
| `ios::trunc`  | 打开文件时截断原有内容   |
| `ios::binary` | 以二进制模式打开      |

例如：

```cpp
ofstream fout("data.txt", ios::app);
```

表示以追加方式打开文件。

---

## 17.15 文本模式和二进制模式

文件可以按照两种主要方式处理：

### 文本模式

```cpp
fstream file("data.txt", ios::in | ios::out);
```

适合处理普通文本数据。

### 二进制模式

```cpp
fstream file("data.dat", ios::in | ios::out | ios::binary);
```

二进制模式下，程序按照字节处理文件内容。

---

## 17.16 文件位置

文件流维护一个当前位置。

主要有两个位置概念：

* 输入位置（get position）
* 输出位置（put position）

可以使用相关函数移动文件位置。

### `seekg()`

移动输入位置：

```cpp
file.seekg(0);
```

### `seekp()`

移动输出位置：

```cpp
file.seekp(0);
```

### `tellg()`

获取当前输入位置：

```cpp
streampos pos = file.tellg();
```

### `tellp()`

获取当前输出位置：

```cpp
streampos pos = file.tellp();
```

---

## 17.17 随机访问文件

通过移动文件位置，可以不按照从头到尾的顺序访问文件。

常见操作：

```cpp
seekg()
seekp()
tellg()
tellp()
```

其中：

* `g` → get → 输入位置
* `p` → put → 输出位置

---

## 17.18 文件流和标准流的关系

文件流与标准输入输出流具有相似的使用方式。

例如标准输出：

```cpp
cout << data;
```

文件输出：

```cpp
fout << data;
```

标准输入：

```cpp
cin >> data;
```

文件输入：

```cpp
fin >> data;
```

它们都建立在 C++ 的流模型之上。

---

## 17.19 流、缓冲区和 `streambuf`

C++ 的输入输出系统建立在流和缓冲区之上。

流对象负责提供输入输出接口，而底层缓冲区负责实际的数据传输。

`streambuf` 是流缓冲区体系中的重要类。

可以通过流对象访问其底层缓冲区：

```cpp
cout.rdbuf()
```

---

## 17.20 重定向流

可以将一个流的缓冲区替换为另一个缓冲区，从而实现输入输出重定向。

例如：

```cpp
cout.rdbuf(file.rdbuf());
```

此时写入 `cout` 的内容可以被重定向到文件。

恢复原来的缓冲区：

```cpp
cout.rdbuf(oldbuf);
```

这种方式可以让程序在不修改大量输出代码的情况下改变输出目标。

---

## 17.21 标准输入输出的重定向

C++ 中的输入输出并不一定只能连接到键盘和屏幕。

通过流缓冲区，可以将：

```text
键盘 → cin
屏幕 ← cout
```

转换为：

```text
文件 → cin
文件 ← cout
```

这体现了 C++ 流系统的重要特点：

> 输入输出接口与具体的数据来源、数据目标相互分离。

---

## 17.22 文件读写的基本流程

### 读取文件

```text
创建输入流
    ↓
打开文件
    ↓
检查文件是否成功打开
    ↓
读取数据
    ↓
检查流状态
    ↓
关闭文件
```

### 写入文件

```text
创建输出流
    ↓
打开文件
    ↓
检查文件是否成功打开
    ↓
写入数据
    ↓
关闭文件
```

---

## 17.23 常用文件流操作总结

| 操作          | 作用          |
| ----------- | ----------- |
| `open()`    | 打开文件        |
| `close()`   | 关闭文件        |
| `is_open()` | 判断文件是否打开    |
| `good()`    | 判断流状态是否正常   |
| `eof()`     | 判断是否到达文件末尾  |
| `fail()`    | 判断操作是否失败    |
| `bad()`     | 判断是否发生严重错误  |
| `clear()`   | 清除流状态       |
| `ignore()`  | 忽略输入缓冲区中的数据 |
| `seekg()`   | 移动输入位置      |
| `seekp()`   | 移动输出位置      |
| `tellg()`   | 获取输入位置      |
| `tellp()`   | 获取输出位置      |
| `rdbuf()`   | 获取流的底层缓冲区   |

---

## 17.24 常见问题

### `>>` 和 `getline()` 混用

例如：

```cpp
int age;
string name;

cin >> age;
getline(cin, name);
```

此时 `getline()` 可能直接读取到前一次输入留下的换行符。

通常需要先处理换行符：

```cpp
cin.ignore();
getline(cin, name);
```

---

### 文件打开失败

不要直接假设文件一定能够打开：

```cpp
ifstream fin("data.txt");

if (!fin)
{
    // 处理打开失败
}
```

可能的原因包括：

* 文件不存在
* 路径错误
* 没有访问权限
* 文件被其他程序占用等

---

### `eof()` 的使用

不推荐直接使用：

```cpp
while (!fin.eof())
{
    // ...
}
```

更推荐直接将读取操作作为循环条件：

```cpp
while (fin >> data)
{
    // ...
}
```

或者：

```cpp
while (getline(fin, line))
{
    // ...
}
```

这样可以确保只有在**实际成功读取数据后**才执行循环体。

---

## 17.25 本章核心知识

本章主要学习 C++ 的输入输出系统，以及如何进行文件操作。

需要重点掌握：

* 流（stream）的基本概念
* `iostream` 的标准输入输出
* `cin`、`cout`、`cerr`、`clog`
* `>>` 和 `<<`
* `getline()`
* 输入流状态
* `good()`、`eof()`、`fail()`、`bad()`
* `clear()` 和 `ignore()`
* `ifstream`
* `ofstream`
* `fstream`
* 文件的打开与关闭
* 文件打开模式
* 文本文件与二进制文件
* 文件位置
* `seekg()`、`seekp()`
* `tellg()`、`tellp()`
* `streambuf`
* `rdbuf()`
* 输入输出重定向

### 核心理解

```text
C++ 输入输出
      │
      └── 流（Stream）
            │
            ├── 标准输入输出
            │     ├── cin
            │     ├── cout
            │     ├── cerr
            │     └── clog
            │
            └── 文件输入输出
                  ├── ifstream
                  ├── ofstream
                  └── fstream
```

本章的核心思想是：

> **把输入和输出抽象成“流”，程序通过统一的流接口处理不同的数据来源和数据目标。**

因此，标准输入、标准输出、文件输入、文件输出虽然数据来源和目标不同，但在 C++ 中都可以使用类似的流操作进行处理。
