# 第14章 C++ 中的代码重用

## 14.1 代码重用

代码重用（Code Reuse）是面向对象编程的重要思想。

C++ 中常见的代码重用方式：

```text id="qzqz0s"
代码重用
│
├── 继承（is-a）
│
├── 包含对象（has-a）
│
├── 私有继承
│
├── 保护继承
│
└── 多重继承
```

本章主要学习如何通过这些机制组合和重用已有的类。

---

# 14.2 包含对象的类

一个类可以将另一个类的对象作为自己的成员。

例如：

```cpp id="jzqjly"
class A
{
    // ...
};

class B
{
private:
    A a;
};
```

这里 `B` 包含一个 `A` 对象。

这种关系称为：

> has-a（拥有一个）

例如：

```text id="8k7k0r"
汽车
 ↓
拥有
 ↓
发动机
```

可以使用：

```cpp id="u3r1v0"
class Car
{
private:
    Engine engine;
};
```

---

# 14.3 has-a 关系

包含关系通常表示：

```text id="3kmt5v"
A has a B
```

例如：

```text id="0q9v6w"
Student
   ↓
has a
   ↓
Name
```

这种设计与继承的：

```text id="1yptm4"
is-a
```

不同。

### is-a

```text id="1c8y4q"
Dog is an Animal
```

适合使用继承。

### has-a

```text id="4fq6s5"
Car has an Engine
```

适合使用组合 / 包含。

---

# 14.4 成员对象的构造

如果一个类包含另一个类的对象，那么构造外部对象时，需要先构造成员对象。

例如：

```cpp id="2c9r4q"
class A
{
public:
    A(int value)
    {
        // ...
    }
};

class B
{
private:
    A a;

public:
    B(int value) : a(value)
    {
    }
};
```

成员对象通过构造函数初始化列表进行初始化。

---

# 14.5 成员对象的构造顺序

成员对象的构造顺序由：

> **成员在类中声明的顺序**

决定，而不是初始化列表中的书写顺序。

例如：

```cpp id="5u2r6b"
class Example
{
private:
    A a;
    B b;

public:
    Example() : b(), a()
    {
    }
};
```

实际构造顺序仍然是：

```text id="g8s0n5"
a
↓
b
↓
Example
```

因此：

> 初始化列表的顺序最好与成员声明顺序保持一致。

---

# 14.6 成员对象的析构顺序

析构顺序与构造顺序相反。

如果成员构造顺序为：

```text id="xq6d9e"
A
↓
B
↓
C
```

析构顺序则为：

```text id="j6e1w5"
C
↓
B
↓
A
```

对象本身最后析构。

---

# 14.7 私有继承

C++ 支持私有继承：

```cpp id="1b7nwm"
class Derived : private Base
{
};
```

私有继承表示基类的公有和保护成员，在派生类中都会成为私有成员。

---

# 14.8 私有继承的访问权限

假设：

```cpp id="9i4p2p"
class Base
{
public:
    void pub();

protected:
    void pro();

private:
    void pri();
};
```

使用私有继承：

```cpp id="6w8y1u"
class Derived : private Base
{
};
```

那么在 `Derived` 中：

```text id="ypg8jv"
Base public
    ↓
Derived private

Base protected
    ↓
Derived private

Base private
    ↓
Derived 不可直接访问
```

---

# 14.9 保护继承

保护继承：

```cpp id="l9yq8k"
class Derived : protected Base
{
};
```

基类的 `public` 和 `protected` 成员在派生类中都会成为 `protected`。

```text id="m6gk5x"
Base public
    ↓
Derived protected

Base protected
    ↓
Derived protected

Base private
    ↓
Derived 不可直接访问
```

---

# 14.10 公有、保护、私有继承

三种继承方式：

```cpp id="h2s4c8"
class D1 : public Base
{
};

class D2 : protected Base
{
};

class D3 : private Base
{
};
```

可以总结为：

| 基类成员        | 公有继承        | 保护继承        | 私有继承      |
| ----------- | ----------- | ----------- | --------- |
| `public`    | `public`    | `protected` | `private` |
| `protected` | `protected` | `protected` | `private` |
| `private`   | 不可直接访问      | 不可直接访问      | 不可直接访问    |

---

# 14.11 继承方式与 is-a 关系

通常：

```text id="pj5zz5"
public inheritance
        ↓
is-a
```

例如：

```text id="j8kq9w"
Student is a Person
```

使用公有继承可以保持这种接口关系。

而私有继承和保护继承更强调：

> 实现层面的代码重用。

---

# 14.12 多重继承

一个类可以同时继承多个基类：

```cpp id="6f2zqq"
class Derived : public Base1,
                public Base2
{
};
```

这种机制称为：

> 多重继承（Multiple Inheritance）

例如：

```text id="p1q4z4"
        Base1       Base2
          \         /
           \       /
            Derived
```

---

# 14.13 多重继承的构造

派生类对象创建时，会依次构造基类对象。

例如：

```cpp id="7j1r3h"
class Derived : public Base1, public Base2
{
};
```

通常构造顺序为：

```text id="q4f7p7"
Base1
  ↓
Base2
  ↓
Derived
```

构造顺序由：

> 基类在继承列表中的声明顺序

决定。

---

# 14.14 多重继承的析构

析构顺序与构造顺序相反。

例如：

```text id="0e7fxp"
Base1
↓
Base2
↓
Derived
```

析构：

```text id="k0k9oh"
Derived
↓
Base2
↓
Base1
```

---

# 14.15 多重继承中的名称冲突

如果两个基类具有同名成员：

```cpp id="7d6h43"
class Base1
{
public:
    void show();
};

class Base2
{
public:
    void show();
};
```

派生类：

```cpp id="h1y3k6"
class Derived : public Base1, public Base2
{
};
```

调用：

```cpp id="w2c4l7"
Derived obj;

obj.show();
```

会产生二义性。

---

# 14.16 解决多重继承的二义性

可以使用作用域解析运算符明确指定基类：

```cpp id="l2v3gy"
obj.Base1::show();
obj.Base2::show();
```

这样可以明确告诉编译器需要调用哪个基类的成员。

---

# 14.17 多重继承中的数据成员

如果多个基类包含同名数据成员，那么派生类对象中会分别存在对应的基类成员。

可以通过作用域进行区分：

```cpp id="z5m5r5"
obj.Base1::value;
obj.Base2::value;
```

---

# 14.18 虚基类

多重继承可能出现经典的：

> 菱形继承（Diamond Inheritance）

结构：

```text id="zv8m0x"
        A
       / \
      B   C
       \ /
        D
```

如果 `B` 和 `C` 都继承自 `A`，那么 `D` 会包含两份 `A`。

---

# 14.19 菱形继承的问题

例如：

```text id="x8s5zt"
        A
       / \
      B   C
       \ /
        D
```

`D` 中可能存在：

```text id="8d3qwe"
A from B
A from C
```

这样访问 `A` 的成员时可能产生二义性。

---

# 14.20 虚基类

可以使用虚继承解决重复的基类子对象问题：

```cpp id="f6vl0y"
class B : virtual public A
{
};

class C : virtual public A
{
};
```

然后：

```cpp id="l3yq7x"
class D : public B, public C
{
};
```

此时 `D` 只包含一份共享的 `A` 基类子对象。

结构：

```text id="2q0n7s"
        A
       / \
   virtual virtual
     /       \
    B         C
     \       /
       \   /
         D
```

---

# 14.21 虚基类的构造

虚基类由：

> **最底层的派生类负责构造**

例如：

```text id="qv6zpc"
        A
       / \
      B   C
       \ /
        D
```

如果 `A` 是虚基类：

```text id="t0f6a3"
D
↓
负责构造 A
```

而不是由 `B` 或 `C` 负责。

---

# 14.22 多重继承中的虚函数

多重继承同样可以使用虚函数实现多态。

例如：

```cpp id="8v1x9y"
class Base1
{
public:
    virtual void show();
};

class Base2
{
public:
    virtual void show();
};
```

派生类可以分别重写不同基类的虚函数。

---

# 14.23 抽象基类

如果一个类包含纯虚函数：

```cpp id="xj4u7g"
virtual void show() = 0;
```

那么这个类就是抽象类。

抽象类：

* 不能直接创建对象
* 用于定义接口
* 可以作为其他类的基类

---

# 14.24 接口与实现

抽象类可以用来定义统一接口：

```text id="h9b6a8"
抽象基类
    ↓
定义接口
    ↓
派生类
    ↓
实现具体功能
```

这与多态机制密切相关。

---

# 14.25 模板类

类模板允许创建与具体数据类型无关的类。

例如：

```cpp id="1s6d2c"
template <class T>
class Stack
{
private:
    T items[10];

public:
    void push(const T & item);
    T pop();
};
```

使用：

```cpp id="v7x8k4"
Stack<int> intStack;
Stack<double> doubleStack;
```

---

# 14.26 类模板的类型参数

类模板可以使用多个类型参数：

```cpp id="4tq9f8"
template <class T, class U>
class Example
{
private:
    T first;
    U second;
};
```

使用：

```cpp id="z7l2j6"
Example<int, double> obj;
```

---

# 14.27 类模板成员函数

类模板的成员函数也需要使用模板参数：

```cpp id="3b0g7u"
template <class T>
void Stack<T>::push(const T & item)
{
    // ...
}
```

这里：

```text id="2c6m7a"
Stack<T>
```

表示当前类是 `Stack` 的某个具体模板实例。

---

# 14.28 模板参数与对象类型

例如：

```cpp id="n8j3fc"
Stack<int> a;
Stack<double> b;
```

实际上：

```text id="5xgqj9"
Stack<int>
```

和：

```text id="7k0kzq"
Stack<double>
```

是不同的具体类型。

---

# 14.29 模板的具体化

当使用：

```cpp id="3m0c6b"
Stack<int>
```

编译器会根据模板生成对应的 `int` 版本。

使用：

```cpp id="q4h7ys"
Stack<double>
```

则生成对应的 `double` 版本。

可以理解为：

```text id="w5l0g7"
模板
 ↓
提供通用结构
 ↓
指定具体类型
 ↓
生成具体类型的类
```

---

# 14.30 模板非类型参数

模板参数不一定必须是类型，也可以是常量。

例如：

```cpp id="5sm8f3"
template <class T, int N>
class Array
{
private:
    T items[N];
};
```

使用：

```cpp id="g4t2c7"
Array<int, 10> arr;
```

这里：

```text id="0cq5pp"
T → 类型参数
N → 非类型参数
```

---

# 14.31 模板默认参数

模板参数可以指定默认值。

例如：

```cpp id="m6q8pn"
template <class T = int>
class Example
{
};
```

这样可以：

```cpp id="p0r2jh"
Example<> a;
```

也可以显式指定：

```cpp id="8p5c0k"
Example<double> b;
```

---

# 14.32 模板与继承

模板类也可以参与继承。

例如：

```cpp id="6c4q8b"
template <class T>
class Base
{
};

template <class T>
class Derived : public Base<T>
{
};
```

模板和继承可以结合使用，构建更加通用的类体系。

---

# 14.33 类模板中的友元

模板类可以声明友元。

例如：

```cpp id="4g7x6n"
template <class T>
class Example
{
    friend void show(Example<T> & obj);
};
```

友元也可以与模板结合。

---

# 14.34 包含与继承的选择

设计类时，需要判断应该使用：

```text id="c7d8px"
继承
```

还是：

```text id="x5k2qz"
包含
```

一般可以使用：

```text id="4s7n5c"
is-a
    ↓
继承

has-a
    ↓
包含
```

例如：

```text id="8l9k3y"
Dog is an Animal
    → 继承

Car has an Engine
    → 包含
```

---

# 14.35 本章常用知识总结

第 14 章主要学习：

* 类的代码重用
* 包含对象
* has-a 关系
* 成员对象的构造和析构
* 私有继承
* 保护继承
* 公有继承
* 多重继承
* 多重继承中的二义性
* 作用域解析
* 菱形继承
* 虚基类
* 虚继承
* 多重继承中的虚函数
* 抽象类
* 类模板
* 模板参数
* 多类型参数
* 模板非类型参数
* 模板默认参数
* 模板与继承
* 模板与友元

---

# 14.36 三种主要代码重用方式

```text id="i5q9t2"
                    代码重用
                       │
          ┌────────────┼────────────┐
          │            │            │
          ↓            ↓            ↓
        继承          包含         模板
          │            │            │
          ↓            ↓            ↓
        is-a         has-a       泛型代码
          │            │            │
          ↓            ↓            ↓
       多态重用      组合重用      类型重用
```

---

# 14.37 继承方式总结

```text id="5m9k0p"
public inheritance
    ↓
最符合 is-a 关系
    ↓
基类接口对外保持可见

protected inheritance
    ↓
基类 public/protected
    ↓
在派生类中变成 protected

private inheritance
    ↓
基类 public/protected
    ↓
在派生类中变成 private
```

---

# 14.38 多重继承体系

```text id="1k2c7x"
              Base1       Base2
                 \         /
                  \       /
                   Derived
```

当多个基类拥有同名成员时：

```text id="5b7x4n"
Derived::member
```

可能产生二义性。

可以通过：

```cpp id="h0x1z7"
DerivedObj.Base1::member();
DerivedObj.Base2::member();
```

明确指定访问哪个基类成员。

---

# 14.39 菱形继承体系

```text id="z9g6b2"
             A
            / \
           B   C
            \ /
             D
```

普通继承：

```text id="m6x3k1"
D
↓
包含两份 A
```

虚继承：

```cpp id="j5s9q4"
class B : virtual public A
{
};

class C : virtual public A
{
};
```

结果：

```text id="k3m8v2"
D
↓
共享一份 A
```

---

# 14.40 模板的核心思想

模板的本质是：

> **把类型从代码中抽象出来，使同一份代码可以处理不同的数据类型。**

例如：

```text id="7h4q1f"
Stack<int>
Stack<double>
Stack<string>
```

虽然类型不同，但可以使用同一种 `Stack<T>` 模板。

---

# 14.41 本章核心思想

第 14 章的重点不是单独记住每一种继承语法，而是理解：

### 1. 包含

```text id="c0v7z2"
has-a
```

通过成员对象组合已有类。

### 2. 继承

```text id="w3q8m6"
is-a
```

通过派生类重用基类接口和实现。

### 3. 多重继承

```text id="p9f2s5"
多个基类
    ↓
一个派生类
```

可以组合多个类的功能，但需要处理二义性和菱形继承问题。

### 4. 模板

```text id="n4r6x8"
类型抽象
    ↓
通用代码
    ↓
不同类型复用
```

因此，本章可以概括为：

```text id="y7k3m0"
C++ 代码重用
      │
      ├── 包含 → has-a
      │
      ├── 继承 → is-a
      │
      ├── 多重继承 → 多个基类组合
      │
      └── 模板 → 泛型代码复用
```

这为后面的标准模板库（STL）和泛型编程打下了基础。
