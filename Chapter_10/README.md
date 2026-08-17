# 第10章 对象和类

## 10.1 过程化编程与面向对象编程

过程化编程主要关注：

```text
数据
+
处理数据的函数
```

面向对象编程则将数据和操作数据的函数组合起来：

```text
对象
│
├── 数据
└── 成员函数
```

C++ 中通过类定义对象的结构和行为。

---

## 10.2 抽象和类

类是一种用户定义类型。

```cpp
class Stock
{
private:
    std::string company;
    long shares;

public:
    void buy(long num);
    void sell(long num);
};
```

可以把类理解为对象的设计模板。

---

## 10.3 类的访问控制

常见访问权限：

```text
public
protected
private
```

其中：

```text
public
↓
外部可以访问

private
↓
通常只有类成员和友元可以访问
```

类默认访问权限是：

```cpp
private
```

---

## 10.4 成员函数

成员函数属于类：

```cpp
class Stock
{
public:
    void show();
};
```

类外定义：

```cpp
void Stock::show()
{
    // ...
}
```

`::` 是作用域解析运算符。

---

## 10.5 使用类对象

定义对象：

```cpp
Stock stock;
```

调用成员函数：

```cpp
stock.show();
```

对象通过：

```text
.
```

访问成员。

---

## 10.6 this 指针

每个非静态成员函数都有一个隐含的 `this` 指针。

例如：

```cpp
class Stock
{
private:
    int shares;

public:
    void setShares(int shares)
    {
        this->shares = shares;
    }
};
```

这里：

```text
this
↓
指向当前对象
```

---

## 10.7 构造函数

构造函数在创建对象时自动调用。

特点：

```text
与类同名
没有返回类型
创建对象时自动执行
```

例如：

```cpp
class Stock
{
public:
    Stock()
    {
    }
};
```

带参数：

```cpp
Stock(const std::string & company, int shares);
```

---

## 10.8 构造函数初始化列表

构造函数可以使用初始化列表：

```cpp
Stock::Stock(const std::string & company, int shares)
    : company(company), shares(shares)
{
}
```

初始化列表在构造函数体执行之前完成成员初始化。

---

## 10.9 默认构造函数

没有参数的构造函数称为默认构造函数：

```cpp
Stock();
```

如果类没有声明任何构造函数，编译器可能生成默认构造函数。

如果类声明了带参数构造函数，则通常需要显式提供默认构造函数才能：

```cpp
Stock stock;
```

---

## 10.10 析构函数

析构函数在对象销毁时自动调用。

形式：

```cpp
~Stock()
{
}
```

特点：

```text
类名前加 ~
没有返回类型
没有参数
一个类只能有一个析构函数
```

---

## 10.11 构造和析构顺序

对象创建：

```text
构造函数
↓
对象开始使用
```

对象销毁：

```text
析构函数
↓
对象释放
```

局部对象通常在离开作用域时自动销毁。

---

## 10.12 对象数组

可以创建对象数组：

```cpp
Stock stocks[3];
```

如果类具有默认构造函数，数组中的每个对象都会调用默认构造函数。

也可以使用初始化列表初始化对象数组。

---

## 10.13 类作用域

类中的成员属于类作用域。

例如：

```cpp
class Example
{
private:
    int value;

public:
    void show();
};
```

类外定义成员函数时需要：

```cpp
void Example::show()
{
    std::cout << value;
}
```

---

## 10.14 作用域为类的常量

可以使用 `static const` 等方式定义类相关常量：

```cpp
class Example
{
public:
    static const int SIZE = 10;
};
```

也可以使用类内枚举：

```cpp
class Example
{
public:
    enum { SIZE = 10 };
};
```

---

## 10.15 作用域内枚举

C++11 支持：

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

作用域内枚举可以避免枚举名称污染外部作用域。

---

## 10.16 抽象数据类型

抽象数据类型（ADT）强调：

```text
数据的表示
+
可以执行的操作
```

同时隐藏内部实现细节。

例如栈：

```text
Stack
│
├── push()
├── pop()
├── isEmpty()
└── ...
```

使用者只需要知道如何使用接口，而不需要知道内部如何实现。

---

## 10.17 数据隐藏

可以将数据放在 `private` 中：

```cpp
class Account
{
private:
    double balance;

public:
    void deposit(double amount);
    void withdraw(double amount);
};
```

外部不能直接：

```cpp
account.balance = -100;
```

而应该通过公开接口操作对象。

---

## 10.18 封装

封装的核心思想：

```text
内部数据
    ↓
隐藏实现细节
    ↓
公开必要接口
    ↓
外部通过接口使用对象
```

---

## 10.19 类设计的基本结构

常见类结构：

```cpp
class ClassName
{
private:
    // 数据成员

public:
    // 构造函数
    // 成员函数
    // 接口
};
```

---

## 10.20 本章核心思想

```text
面向对象编程
        │
        ↓
      类 Class
        │
   ┌────┴────┐
   ↓         ↓
数据成员   成员函数
   │         │
   └────┬────┘
        ↓
      对象 Object
```

重点掌握：

* 过程化编程
* 面向对象编程
* 类
* 对象
* `public`
* `private`
* 成员函数
* 作用域解析运算符 `::`
* `this` 指针
* 构造函数
* 默认构造函数
* 析构函数
* 对象数组
* 类作用域
* 类常量
* 作用域内枚举
* 抽象数据类型
* 数据隐藏
* 封装