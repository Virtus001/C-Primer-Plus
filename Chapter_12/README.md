# 第12章 类和动态内存分配

## 12.1 在类构造函数中使用 `new` 分配内存

如果类的数据成员指针指向通过 `new` 动态分配的内存，那么类通常需要负责这块内存的释放。

基本原则：

```text
new      → delete
new[]    → delete[]
```

例如：

```cpp
class String
{
private:
    char * str;

public:
    String(const char * s)
    {
        str = new char[std::strlen(s) + 1];
        std::strcpy(str, s);
    }

    ~String()
    {
        delete[] str;
    }
};
```

这里：

```text
构造函数
    ↓
new[]
    ↓
动态分配字符数组

析构函数
    ↓
delete[]
    ↓
释放字符数组
```

---

## 12.2 `new` 和 `delete` 必须匹配

必须保证：

```text
new      ↔ delete
new[]    ↔ delete[]
```

例如：

```cpp
int * p = new int;
delete p;
```

数组：

```cpp
int * p = new int[10];
delete[] p;
```

不能混用：

```cpp
int * p = new int[10];
delete p;       // 错误
```

也不能：

```cpp
int * p = new int;
delete[] p;     // 错误
```

---

## 12.3 多个构造函数与动态内存

如果一个类包含指向动态内存的指针成员，那么不同构造函数必须以一致的方式管理该指针。

原因是：

> 一个类通常只有一个析构函数，而析构函数必须能够正确处理所有构造函数产生的对象。

因此，如果：

```text
构造函数 A → new
构造函数 B → new
```

那么析构函数必须能够统一使用正确的 `delete` 方式释放。

---

## 12.4 析构函数

析构函数在对象生命周期结束时自动调用。

基本形式：

```cpp
~ClassName();
```

例如：

```cpp
class String
{
public:
    ~String();
};
```

定义：

```cpp
String::~String()
{
    delete[] str;
}
```

如果类使用 `new` 动态分配了资源，析构函数通常负责释放这些资源。

---

## 12.5 使用 `new` 创建类对象

使用 `new` 为类对象分配内存时：

```cpp
ClassName * p = new ClassName;
```

会调用构造函数。

使用：

```cpp
delete p;
```

释放对象时，会自动调用析构函数。

例如：

```cpp
ClassName * p = new ClassName;
delete p;
```

执行过程：

```text
new
 ↓
分配对象内存
 ↓
调用构造函数

delete
 ↓
调用析构函数
 ↓
释放对象内存
```

---

## 12.6 定位 `new`

定位 `new`（placement new）允许在已经分配好的内存中创建对象。

例如：

```cpp
char buffer[1024];

ClassName * p = new(buffer) ClassName;
```

这里：

```text
buffer
 ↓
已经存在的一块内存
 ↓
placement new
 ↓
在这块内存中构造 ClassName 对象
```

定位 `new` 本身不会像普通 `new` 那样重新分配内存。

---

## 12.7 定位 `new` 必须显式调用析构函数

使用定位 `new` 创建的对象不能通过普通：

```cpp
delete p;
```

来释放。

因为对象使用的是已经存在的内存。

需要显式调用析构函数：

```cpp
p->~ClassName();
```

例如：

```cpp
char buffer[1024];

ClassName * p = new(buffer) ClassName;

p->~ClassName();
```

过程：

```text
placement new
    ↓
构造对象

显式调用析构函数
    ↓
销毁对象

原始 buffer
    ↓
仍然由原来的方式管理
```

---

## 12.8 初始化列表

构造函数初始化列表位于：

> 构造函数参数列表右括号之后、函数体之前。

例如：

```cpp
ClassName::ClassName(parameter_list)
    : member1(value1), member2(value2)
{
}
```

例如：

```cpp
class Example
{
private:
    int x;
    int y;

public:
    Example(int a, int b)
        : x(a), y(b)
    {
    }
};
```

---

## 12.9 初始化列表的特点

初始化列表：

- 只能用于构造函数
- 可以直接初始化数据成员
- 对于类对象成员通常效率更高
- `const` 数据成员必须使用初始化列表
- 引用成员必须使用初始化列表
- 初始化顺序由成员声明顺序决定

---

## 12.10 初始化列表与 `const` 成员

非静态 `const` 数据成员不能先默认构造后再赋值。

例如：

```cpp
class Example
{
private:
    const int value;

public:
    Example(int v)
        : value(v)
    {
    }
};
```

必须在初始化阶段初始化：

```text
创建对象
    ↓
初始化 const 成员
    ↓
执行构造函数体
```

---

## 12.11 初始化列表与引用成员

引用成员也必须在初始化列表中初始化。

例如：

```cpp
class Example
{
private:
    int & ref;

public:
    Example(int & value)
        : ref(value)
    {
    }
};
```

原因是引用必须在创建时绑定到某个对象，不能先创建一个未绑定的引用再进行赋值。

---

## 12.12 成员初始化顺序

初始化顺序由：

> 数据成员在类中的声明顺序

决定。

例如：

```cpp
class Example
{
private:
    int a;
    int b;

public:
    Example()
        : b(2), a(1)
    {
    }
};
```

实际初始化顺序仍然是：

```text
a
↓
b
```

而不是：

```text
b
↓
a
```

因此：

> 初始化列表最好按照成员声明顺序书写。

---

## 12.13 默认复制构造函数与浅拷贝

如果类包含指针成员，并且指针指向动态分配的内存，默认复制构造函数只会复制指针的值。

例如：

```cpp
class String
{
private:
    char * str;
};
```

如果：

```cpp
String a("hello");
String b = a;
```

默认复制可能形成：

```text
a.str ─────┐
           ↓
        "hello"
           ↑
           │
b.str ─────┘
```

两个对象指向同一块内存。

这种复制称为：

> 浅拷贝（shallow copy）

---

## 12.14 浅拷贝的问题

如果两个对象共享同一块动态内存：

```text
对象 A ──┐
         ↓
       动态内存
         ↑
对象 B ──┘
```

当其中一个对象析构：

```cpp
delete[] str;
```

那么另一对象的指针就会变成悬空指针。

之后另一个对象再次析构时，可能再次释放同一块内存，从而产生：

> double delete

等严重问题。

---

## 12.15 深拷贝

深拷贝不是复制指针本身，而是：

> 重新分配一块内存，并复制原对象中的数据。

例如：

```cpp
String::String(const String & s)
{
    len = s.len;
    str = new char[len + 1];
    std::strcpy(str, s.str);
}
```

复制后：

```text
对象 A ──→ 内存 A
             "hello"

对象 B ──→ 内存 B
             "hello"
```

两个对象拥有各自独立的动态内存。

---

## 12.16 复制构造函数

复制构造函数通常形式为：

```cpp
ClassName(const ClassName & obj);
```

例如：

```cpp
String::String(const String & s)
{
    len = s.len;
    str = new char[len + 1];
    std::strcpy(str, s.str);
}
```

调用：

```cpp
String a("hello");
String b(a);
```

或者：

```cpp
String b = a;
```

都可能调用复制构造函数。

---

## 12.17 赋值运算符与复制构造函数的区别

复制构造：

```cpp
String b = a;
```

是在：

> 创建一个新对象。

赋值：

```cpp
b = a;
```

是在：

> 两个已经存在的对象之间进行赋值。

因此它们不是同一个操作。

```text
复制构造函数
    ↓
新对象 ← 已有对象

赋值运算符
    ↓
已有对象 ← 已有对象
```

---

## 12.18 重载赋值运算符

如果类使用动态内存，通常需要自己定义赋值运算符。

例如：

```cpp
String & String::operator=(const String & s)
{
    if (this == &s)
        return *this;

    delete[] str;

    len = s.len;
    str = new char[len + 1];
    std::strcpy(str, s.str);

    return *this;
}
```

---

## 12.19 为什么赋值运算符要检查自我赋值

例如：

```cpp
a = a;
```

如果不进行检查：

```cpp
delete[] str;
```

会先释放自己的数据。

然后再尝试从已经释放的数据中复制：

```cpp
std::strcpy(str, s.str);
```

就会出现错误。

因此通常需要：

```cpp
if (this == &s)
    return *this;
```

---

## 12.20 `operator=` 返回 `*this`

赋值运算符通常返回当前对象的引用：

```cpp
return *this;
```

例如：

```cpp
String & String::operator=(const String & s)
{
    // ...
    return *this;
}
```

这样可以支持：

```cpp
a = b = c;
```

因为：

```text
b = c
    ↓
返回 b 的引用
    ↓
a = b
```

---

## 12.21 动态内存与特殊成员函数

如果类使用动态内存，通常需要特别关注：

```text
析构函数
复制构造函数
赋值运算符
```

传统上可以概括为：

> Rule of Three（三法则）

如果一个类需要自定义其中一个，通常也需要认真考虑另外两个。

---

## 12.22 三法则

如果类拥有需要手动释放的资源，通常需要考虑：

```text
析构函数
复制构造函数
赋值运算符
```

原因：

```text
析构函数
    ↓
释放资源

复制构造函数
    ↓
复制对象时正确管理资源

赋值运算符
    ↓
赋值时正确管理资源
```

---

## 12.23 默认复制与动态内存

可以总结：

```text
类没有动态资源
    ↓
默认复制通常可以正常工作

类拥有动态资源
    ↓
默认复制可能只复制指针
    ↓
浅拷贝
    ↓
多个对象共享同一资源
    ↓
可能出现 double delete
```

因此需要考虑深拷贝。

---

## 12.24 类的动态内存管理模型

一个使用动态内存的类可以理解为：

```text
对象
 │
 ├── 普通数据成员
 │
 └── 指针成员
       │
       ↓
    动态内存
```

对象负责：

```text
申请资源
    ↓
使用资源
    ↓
复制时正确复制资源
    ↓
赋值时正确管理资源
    ↓
析构时释放资源
```

---

## 12.25 返回对象与临时对象

函数可以返回类对象：

```cpp
Time add(const Time & a, const Time & b)
{
    Time temp;
    return temp;
}
```

返回对象时可能产生临时对象。

现代 C++ 编译器会进行各种优化，但理解对象的创建、复制和销毁过程仍然非常重要。

---

## 12.26 对象数组与动态内存

可以使用 `new` 创建对象数组：

```cpp
ClassName * p = new ClassName[10];
```

释放时必须使用：

```cpp
delete[] p;
```

这样会依次调用数组中对象的析构函数。

对应关系：

```text
new ClassName[10]
        ↓
delete[] p
        ↓
调用每个对象的析构函数
```

---

## 12.27 动态对象与析构函数

如果：

```cpp
ClassName * p = new ClassName;
```

释放：

```cpp
delete p;
```

会调用：

```cpp
~ClassName();
```

如果：

```cpp
ClassName * p = new ClassName[10];
```

释放：

```cpp
delete[] p;
```

会对数组中的对象执行析构。

---

## 12.28 `this` 指针

成员函数可以通过 `this` 指针访问当前对象。

例如：

```cpp
class Example
{
private:
    int value;

public:
    Example & setValue(int value)
    {
        this->value = value;
        return *this;
    }
};
```

这里：

```cpp
this->value
```

表示当前对象的数据成员。

---

## 12.29 `this` 与自我赋值检查

赋值运算符中经常使用：

```cpp
if (this == &s)
    return *this;
```

其中：

```text
this
    ↓
当前对象地址

&s
    ↓
参数对象地址
```

如果两者相同：

```text
this == &s
```

说明：

```cpp
a = a;
```

属于自我赋值。

---

## 12.30 本章核心知识结构

```text
第12章 类和动态内存分配
│
├── new / delete
│   ├── new ↔ delete
│   └── new[] ↔ delete[]
│
├── 类对象的动态分配
│   ├── new ClassName
│   └── delete p
│
├── 定位 new
│   ├── placement new
│   └── 显式调用析构函数
│
├── 初始化列表
│   ├── const 成员
│   ├── 引用成员
│   └── 成员初始化顺序
│
└── 动态内存类的复制
    ├── 浅拷贝
    ├── 深拷贝
    ├── 复制构造函数
    ├── 赋值运算符
    ├── 析构函数
    └── 三法则
```

---

## 12.31 深拷贝完整示例

```cpp
class String
{
private:
    char * str;
    int len;

public:
    String(const char * s)
    {
        len = std::strlen(s);
        str = new char[len + 1];
        std::strcpy(str, s);
    }

    String(const String & s)
    {
        len = s.len;
        str = new char[len + 1];
        std::strcpy(str, s.str);
    }

    String & operator=(const String & s)
    {
        if (this == &s)
            return *this;

        delete[] str;

        len = s.len;
        str = new char[len + 1];
        std::strcpy(str, s.str);

        return *this;
    }

    ~String()
    {
        delete[] str;
    }
};
```

这个类完整展示了：

```text
构造函数
    ↓
new[]

复制构造函数
    ↓
深拷贝

operator=
    ↓
释放旧资源
    ↓
重新分配
    ↓
深拷贝
    ↓
返回 *this

析构函数
    ↓
delete[]
```

---

## 12.32 本章最重要的对应关系

```text
new
 ↓
delete

new[]
 ↓
delete[]

普通 new 创建对象
 ↓
delete
 ↓
自动调用析构函数

placement new
 ↓
显式调用析构函数
 ↓
不能使用普通 delete 释放原始存储空间
```

---

## 12.33 动态内存类的复制关系

```text
默认复制构造函数
        ↓
复制指针值
        ↓
浅拷贝
        ↓
多个对象共享资源
        ↓
可能产生 double delete

自定义复制构造函数
        ↓
重新分配内存
        ↓
复制实际数据
        ↓
深拷贝
        ↓
每个对象拥有独立资源
```

---

## 12.34 本章重点记忆

```text
类中使用 new
    ↓
析构函数中必须释放

new 和 delete 必须匹配
new[] 和 delete[] 必须匹配

类拥有动态内存
    ↓
默认复制可能产生浅拷贝
    ↓
需要考虑深拷贝

深拷贝
    ↓
复制数据
    ↓
而不是复制指针

动态内存类
    ↓
析构函数
复制构造函数
赋值运算符
    ↓
三法则

const 成员
    ↓
初始化列表

引用成员
    ↓
初始化列表

初始化顺序
    ↓
成员声明顺序

placement new
    ↓
在已有内存中构造对象
    ↓
显式调用析构函数
```

---

## 12.35 本章核心思想

第12章的核心是：

> **当类开始自己管理动态资源时，默认的对象复制和销毁机制可能已经不够用了。**

因此需要理解：

```text
资源管理
    ↓
构造函数申请资源
    ↓
复制构造函数正确复制资源
    ↓
赋值运算符正确管理资源
    ↓
析构函数释放资源
```

可以概括为：

```text
类
 ↓
拥有动态资源
 ↓
必须考虑资源所有权
 ↓
深拷贝
 ↓
析构函数 + 复制构造函数 + 赋值运算符
```

---

## 12.36 本章与前面章节的联系

```text
第10章
对象和类
    ↓
学习类的基本结构

第11章
使用类
    ↓
运算符重载、友元、类型转换

第12章
类和动态内存分配
    ↓
让类能够安全管理动态资源

第13章
类继承
    ↓
在已有类的基础上建立新的类
```

第12章的重点可以归纳为：

```text
资源管理
    +
对象复制
    +
对象销毁
    +
初始化
    ↓
安全地管理动态内存
```