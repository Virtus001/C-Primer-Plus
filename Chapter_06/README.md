# 第6章 分支语句和逻辑运算符

## 6.1 if 语句

基本形式：

```cpp
if (condition)
{
    // ...
}
```

可以使用 `else`：

```cpp
if (condition)
{
    // ...
}
else
{
    // ...
}
```

多个条件：

```cpp
if (condition1)
{
}
else if (condition2)
{
}
else
{
}
```

---

## 6.2 逻辑表达式

逻辑运算符：

```text
&&   逻辑与
||   逻辑或
!    逻辑非
```

例如：

```cpp
if (age >= 18 && age <= 60)
{
}
```

---

## 6.3 短路求值

对于：

```cpp
A && B
```

如果 `A` 为假，则不需要计算 `B`。

对于：

```cpp
A || B
```

如果 `A` 为真，则不需要计算 `B`。

这种行为称为短路求值。

---

## 6.4 cctype 字符函数

头文件：

```cpp
#include <cctype>
```

常见函数：

```text
isalpha()   是否为字母
isdigit()   是否为数字
isalnum()   是否为字母或数字
isspace()   是否为空白字符
islower()   是否为小写字母
isupper()   是否为大写字母
tolower()   转小写
toupper()   转大写
```

---

## 6.5 条件运算符

条件运算符：

```cpp
condition ? expression1 : expression2
```

例如：

```cpp
int max = a > b ? a : b;
```

含义：

```text
条件为真
    ↓
expression1

条件为假
    ↓
expression2
```

---

## 6.6 switch

基本形式：

```cpp
switch (value)
{
    case 1:
        // ...
        break;

    case 2:
        // ...
        break;

    default:
        // ...
        break;
}
```

`switch` 根据表达式的值选择对应的 `case`。

---

## 6.7 break

`break` 可以立即结束当前循环或 `switch`。

```cpp
for (...)
{
    if (condition)
        break;
}
```

---

## 6.8 continue

`continue` 会跳过当前循环剩余部分，进入下一次循环。

```cpp
for (...)
{
    if (condition)
        continue;

    // ...
}
```

---

## 6.9 输入循环

可以通过输入状态控制循环：

```cpp
int value;

while (std::cin >> value)
{
    // 处理输入
}
```

也可以使用哨兵值结束循环：

```cpp
while (value != 0)
{
    // ...
}
```

---

## 6.10 简单文件输入输出

文件输入输出可以使用：

```cpp
#include <fstream>
```

输入：

```cpp
std::ifstream inFile("data.txt");
```

输出：

```cpp
std::ofstream outFile("data.txt");
```

基本思想：

```text
程序
 ↓
文件流
 ↓
磁盘文件
```

---

## 6.11 本章核心思想

```text
程序分支
│
├── if / else
├── 逻辑运算符
├── 条件运算符 ?:
├── switch
├── break
└── continue
```

重点掌握：

* `if`
* `else`
* `&&`
* `||`
* `!`
* 短路求值
* `<cctype>` 字符函数
* 条件运算符
* `switch`
* `break`
* `continue`
* 输入循环
* 基本文件输入输出