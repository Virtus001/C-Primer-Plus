# 第13章 类继承

## 13.1 继承

继承（Inheritance）允许根据一个已有的类创建新的类。

已有的类称为：

> 基类（Base Class）

新创建的类称为：

> 派生类（Derived Class）

基本形式：

```cpp
class Derived : public Base
{
};
```

继承的核心思想：

```text
已有类
  ↓
基类
  ↓
派生类
  ↓
重用已有代码
+
增加新的功能
```

---

## 13.2 派生类和基类之间的 `is-a` 关系

公有继承通常表示：

> 派生类 is-a 基类

例如：

```cpp
class Animal
{
};

class Dog : public Animal
{
};
```

表示：

```text
Dog is an Animal
```

这种关系称为：

> is-a 关系

---

## 13.3 基类和派生类示例

```cpp
class Animal
{
public:
    void Kind()
    {
        std::cout << "Animal";
    }

    void Eat()
    {
        std::cout << "Animal eating";
    }

    virtual void Sound()
    {
        std::cout << "Animal sound";
    }
};

class Dog : public Animal
{
public:
    void Eat()
    {
        std::cout << "Dog eating";
    }

    void Sound() override
    {
        std::cout << "Dog barking";
    }

    void WagTail()
    {
        std::cout << "Dog wagging tail";
    }
};
```

这里：

```text
Animal
    ↓
基类

Dog
    ↓
派生类
```

---

## 13.4 派生类可以使用基类成员

如果基类成员是可访问的，派生类对象可以使用基类成员。

例如：

```cpp
Dog dog;

dog.Kind();
```

因为 `Kind()` 是从 `Animal` 继承来的。

---

## 13.5 派生类可以增加自己的成员

派生类可以在继承基类功能的同时增加新的成员。

例如：

```cpp
class Dog : public Animal
{
public:
    void WagTail()
    {
        std::cout << "Dog wagging tail";
    }
};
```

这里：

```text
Animal
    ↓
已有功能

Dog
    ↓
继承 Animal
    +
增加 WagTail()
```

---

## 13.6 基类指针指向派生类对象

基类指针可以在不进行显式类型转换的情况下指向派生类对象：

```cpp
Dog dog;

Animal * ptr = &dog;
```

这是合法的，因为：

```text
Dog is an Animal
```

也可以：

```cpp
Animal * ptr = new Dog;
```

---

## 13.7 基类引用引用派生类对象

基类引用也可以直接引用派生类对象：

```cpp
Dog dog;

Animal & ref = dog;
```

不需要显式类型转换。

因此：

```text
派生类对象
    ↓
基类指针
```

和：

```text
派生类对象
    ↓
基类引用
```

都可以进行向上转换。

---

## 13.8 基类指针或引用的访问限制

虽然：

```cpp
Animal * ptr = new Dog;
```

是合法的，但：

```cpp
ptr->WagTail();
```

不合法。

因为 `ptr` 的声明类型是：

```cpp
Animal *
```

而 `Animal` 中没有：

```cpp
WagTail()
```

因此：

> 基类指针能够调用的方法，必须在基类接口中声明。

例如：

```cpp
ptr->Eat();
```

合法。

```cpp
ptr->WagTail();
```

不合法。

---

## 13.9 非虚函数与虚函数

考虑：

```cpp
Animal * ptr = new Dog;
```

如果：

```cpp
Animal::Eat()
```

不是虚函数：

```cpp
ptr->Eat();
```

调用的是：

```text
Animal::Eat()
```

而如果：

```cpp
Animal::Sound()
```

是虚函数：

```cpp
ptr->Sound();
```

调用的是：

```text
Dog::Sound()
```

因此：

```text
非虚函数
    ↓
看指针 / 引用的声明类型

虚函数
    ↓
看对象的实际类型
```

---

## 13.10 多态

多态（Polymorphism）的核心思想是：

> 使用基类接口表示不同的派生类对象，并让不同派生类执行自己的行为。

例如：

```cpp
Animal * ptr = new Dog;

ptr->Sound();
```

虽然：

```text
ptr 的类型 → Animal*
```

但：

```text
实际对象 → Dog
```

由于 `Sound()` 是虚函数，因此最终调用：

```cpp
Dog::Sound()
```

---

## 13.11 实现多态公有继承的机制

实现多态公有继承主要依靠：

```text
继承
+
虚函数
+
基类指针 / 引用
```

派生类可以：

```text
继承基类接口
    ↓
重新定义虚函数
    ↓
通过基类指针 / 引用调用
    ↓
运行时决定实际调用哪个版本
```

---

## 13.12 静态联编

将函数调用与具体函数代码关联起来的过程称为：

> 函数名联编（Binding）

静态联编：

> 又称早期联编，在编译过程中进行联编。

例如：

```cpp
Animal * ptr = new Dog;

ptr->Eat();
```

如果 `Eat()` 是非虚函数，那么编译器根据指针类型确定调用：

```text
Animal::Eat()
```

---

## 13.13 动态联编

动态联编：

> 又称晚期联编，在程序运行过程中确定具体调用的函数。

虚函数支持动态联编。

例如：

```cpp
Animal * ptr = new Dog;

ptr->Sound();
```

如果：

```cpp
virtual void Sound();
```

则运行时根据对象的实际类型决定调用：

```text
Dog::Sound()
```

---

## 13.14 静态联编与动态联编

```text
函数调用联编
│
├── 静态联编
│   ├── 早期联编
│   └── 编译时确定
│
└── 动态联编
    ├── 晚期联编
    └── 运行时确定
```

核心区别：

```text
非虚函数
    ↓
静态联编

虚函数
    ↓
动态联编
```

---

## 13.15 虚函数

在基类中使用：

```cpp
virtual void Sound();
```

声明虚函数。

派生类可以重新定义：

```cpp
void Sound() override;
```

例如：

```cpp
class Animal
{
public:
    virtual void Sound()
    {
        std::cout << "Animal sound";
    }
};

class Dog : public Animal
{
public:
    void Sound() override
    {
        std::cout << "Dog barking";
    }
};
```

---

## 13.16 `override`

`override` 用于明确表示：

> 派生类中的函数试图重写基类虚函数。

例如：

```cpp
void Sound() override;
```

使用 `override` 可以让编译器帮助检查函数是否真的重写了基类虚函数。

---

## 13.17 派生类没有重新定义虚函数

如果派生类没有重新定义基类的虚函数，那么会继续使用继承来的版本。

例如：

```cpp
class Animal
{
public:
    virtual void Sound()
    {
        std::cout << "Animal";
    }
};

class Dog : public Animal
{
};
```

此时：

```cpp
Dog dog;
dog.Sound();
```

调用：

```text
Animal::Sound()
```

如果存在更深的继承链，则使用继承体系中最新的虚函数版本。

---

## 13.18 派生类重新定义函数会隐藏基类同名函数

如果派生类定义了与基类同名的函数，即使参数不同，也可能隐藏基类的同名函数。

例如：

```cpp
class Base
{
public:
    void show();
    void show(int);
};

class Derived : public Base
{
public:
    void show(double);
};
```

此时：

```cpp
Derived obj;

obj.show(1.0);
```

可以调用派生类版本。

但是基类的：

```cpp
show()
show(int)
```

可能被隐藏。

---

## 13.19 函数隐藏与 `using`

如果希望在派生类中重新引入基类同名函数，可以使用：

```cpp
using Base::show;
```

例如：

```cpp
class Derived : public Base
{
public:
    using Base::show;

    void show(double);
};
```

这样可以同时使用基类的 `show()` 重载版本和派生类自己的 `show(double)`。

---

## 13.20 虚函数重定义的要求

如果派生类希望重写基类虚函数，应保证函数原型匹配。

例如：

```cpp
class Base
{
public:
    virtual void show(int);
};

class Derived : public Base
{
public:
    void show(int) override;
};
```

如果参数列表不一致：

```cpp
void show(double);
```

那么这并不是对：

```cpp
virtual void show(int);
```

的重写，而是一个新的函数，并可能隐藏基类同名函数。

---

## 13.21 虚函数的协变返回类型

在特定条件下，派生类重写虚函数时可以使用协变返回类型。

例如基类：

```cpp
class Base
{
public:
    virtual Base * clone();
};
```

派生类：

```cpp
class Derived : public Base
{
public:
    Derived * clone() override;
};
```

返回类型从：

```text
Base*
```

变为：

```text
Derived*
```

这是允许的协变返回类型。

同样适用于相应的引用类型。

---

## 13.22 虚析构函数

如果一个类作为多态基类使用，通常应该将析构函数声明为虚函数：

```cpp
class Base
{
public:
    virtual ~Base()
    {
    }
};
```

这样：

```cpp
Base * ptr = new Derived;

delete ptr;
```

可以正确执行：

```text
Derived::~Derived()
    ↓
Base::~Base()
```

从而正确销毁整个派生类对象。

---

## 13.23 为什么基类析构函数应该是虚函数

考虑：

```cpp
Base * ptr = new Derived;
delete ptr;
```

如果基类析构函数不是虚函数，可能只调用：

```text
Base::~Base()
```

而没有正确调用：

```text
Derived::~Derived()
```

因此：

> 作为多态基类时，通常应给基类定义虚析构函数。

---

## 13.24 虚函数与友元

友元函数不能是虚函数。

原因是：

```text
虚函数
    ↓
必须是成员函数

友元函数
    ↓
不是成员函数
```

因此：

> 友元不能成为虚函数。

---

## 13.25 派生类的构造与析构

创建派生类对象时：

```text
基类构造函数
    ↓
派生类构造函数
```

析构时顺序相反：

```text
派生类析构函数
    ↓
基类析构函数
```

可以概括为：

```text
构造：
Base → Derived

析构：
Derived → Base
```

---

## 13.26 派生类构造函数与基类构造函数

派生类对象包含基类部分。

因此构造派生类对象时，需要先构造基类部分。

例如：

```cpp
class Derived : public Base
{
public:
    Derived(int x)
        : Base(x)
    {
    }
};
```

这里：

```cpp
Base(x)
```

用于调用基类构造函数。

---

## 13.27 派生类不能直接初始化基类私有成员

如果基类有：

```cpp
class Base
{
private:
    int value;
};
```

派生类不能直接访问：

```cpp
value = 10;       // 错误
```

应该通过：

```text
基类构造函数
或
基类提供的成员函数
```

进行初始化或操作。

---

## 13.28 `protected`

`protected` 与 `private` 的主要区别体现在派生类上。

| 访问位置 | `public` | `protected` | `private` |
|:---:|:---:|:---:|:---:|
| 外部世界 | 可以访问 | 不可以访问 | 不可以访问 |
| 派生类 | 可以访问 | 可以访问 | 不可以访问 |
| 本类内部 | 可以访问 | 可以访问 | 可以访问 |

例如：

```cpp
class Base
{
protected:
    int value;
};

class Derived : public Base
{
public:
    void setValue()
    {
        value = 10;
    }
};
```

派生类可以直接访问 `protected` 成员。

---

## 13.29 三种继承方式

C++ 支持三种主要继承方式：

```text
public
protected
private
```

例如：

```cpp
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

---

## 13.30 公有继承

公有继承：

```cpp
class Derived : public Base
{
};
```

访问权限：

```text
Base public
    ↓
Derived public

Base protected
    ↓
Derived protected

Base private
    ↓
Derived 不可直接访问
```

公有继承最能体现：

```text
is-a
```

关系。

---

## 13.31 保护继承

保护继承：

```cpp
class Derived : protected Base
{
};
```

访问权限：

```text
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

## 13.32 私有继承

私有继承：

```cpp
class Derived : private Base
{
};
```

访问权限：

```text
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

## 13.33 三种继承方式总结

| 基类成员 | 公有继承 | 保护继承 | 私有继承 |
|:---:|:---:|:---:|:---:|
| `public` | `public` | `protected` | `private` |
| `protected` | `protected` | `protected` | `private` |
| `private` | 不可直接访问 | 不可直接访问 | 不可直接访问 |

---

## 13.34 向上转换

派生类对象可以自动转换为基类指针或基类引用。

例如：

```cpp
Dog dog;

Animal * ptr = &dog;
Animal & ref = dog;
```

这种转换称为：

> 向上转换（upcasting）

可以总结为：

```text
派生类对象
    ↓
基类指针 / 基类引用
```

通常不需要显式类型转换。

---

## 13.35 基类指针、引用与多态

```cpp
Animal * ptr = new Dog;
Animal & ref = dog;
```

基类指针或引用提供：

```text
基类接口
```

而虚函数可以让：

```text
实际执行
```

根据派生类对象决定。

因此：

```text
基类接口
    ↓
基类指针 / 引用
    ↓
虚函数
    ↓
派生类行为
```

这就是运行时多态的重要基础。

---

## 13.36 抽象基类

抽象基类（Abstract Base Class，ABC）用于定义一个通用接口。

如果类包含纯虚函数：

```cpp
virtual void show() = 0;
```

则该类成为抽象类。

例如：

```cpp
class Animal
{
public:
    virtual void Sound() = 0;
};
```

---

## 13.37 纯虚函数

纯虚函数的形式：

```cpp
virtual void show() = 0;
```

其中：

```text
= 0
```

表示纯虚函数。

抽象类不能直接创建对象：

```cpp
Animal a;       // 错误
```

但是可以：

```cpp
Animal * ptr = new Dog;
```

前提是 `Dog` 实现了所有必要的纯虚函数。

---

## 13.38 抽象类与纯虚函数

可以理解为：

```text
纯虚函数
    ↓
类至少包含一个纯虚函数
    ↓
类成为抽象类
    ↓
不能直接创建对象
    ↓
主要用于定义接口
```

需要注意：

> 虚函数必须提供定义，纯虚函数可以不提供定义。

---

## 13.39 抽象基类的作用

抽象基类主要用于：

```text
定义统一接口
        ↓
不同派生类分别实现
        ↓
通过基类指针 / 引用使用
        ↓
实现多态
```

例如：

```text
Animal
  ↓
定义 Sound()

Dog
  ↓
实现 barking

Cat
  ↓
实现 meowing
```

使用：

```cpp
Animal * ptr;
```

即可统一操作不同的动物对象。

---

## 13.40 继承与动态内存分配

如果基类使用动态内存，派生类也使用动态内存，那么需要分别考虑资源管理。

可以总结：

| 情况 | 析构函数 | 复制构造函数 | 赋值运算符 |
|:---:|:---:|:---:|:---:|
| 基类使用 `new`，派生类不使用 `new` | 基类需要正确管理 | 通常由基类负责 | 通常由基类负责 |
| 基类使用 `new`，派生类也使用 `new` | 两者都需要正确管理 | 两者都需要正确管理 | 两者都需要正确管理 |

核心原则：

> 哪个类负责动态资源，哪个类就需要负责正确的资源管理。

---

## 13.41 派生类的复制

如果派生类包含自己的动态资源，那么复制派生类对象时，需要同时正确复制：

```text
基类部分
+
派生类部分
```

例如：

```text
Derived object
│
├── Base 部分
│
└── Derived 自己的部分
```

复制时不能只复制派生类新增的数据，而忽略基类部分。

---

## 13.42 派生类赋值

派生类赋值时同样需要正确处理：

```text
Base 部分
+
Derived 部分
```

如果派生类定义自己的赋值运算符，通常需要先处理基类部分，再处理派生类自己的资源。

例如可以调用：

```cpp
Base::operator=(other);
```

然后处理派生类自己的数据。

---

## 13.43 继承中的特殊成员函数

对于包含动态资源的继承体系，需要关注：

```text
基类
├── 析构函数
├── 复制构造函数
└── 赋值运算符

派生类
├── 析构函数
├── 复制构造函数
└── 赋值运算符
```

资源属于哪个类，就由哪个类负责对应的资源管理。

---

## 13.44 继承中的对象模型

可以把派生类对象理解为：

```text
派生类对象
│
├── 基类子对象
│
└── 派生类新增成员
```

因此构造时：

```text
基类部分
    ↓
派生类部分
```

析构时：

```text
派生类部分
    ↓
基类部分
```

---

## 13.45 虚函数的注意事项

有关虚函数的重要注意事项：

- 多态基类通常应具有虚析构函数
- 友元不能是虚函数
- 派生类没有重新定义虚函数时，会使用继承来的版本
- 派生类重新定义同名函数可能隐藏基类同名函数
- 重写虚函数时应确保函数原型正确
- 可以使用 `override` 帮助检查重写关系
- 基类重载函数如果需要在派生类中全部保留，应使用 `using` 或重新提供相应版本
- 返回类型在满足条件时可以使用协变返回类型

---

## 13.46 本章知识结构

```text
第13章 类继承
│
├── 基类与派生类
│   ├── is-a
│   ├── 基类指针
│   └── 基类引用
│
├── 继承方式
│   ├── public
│   ├── protected
│   └── private
│
├── 多态
│   ├── 虚函数
│   ├── 静态联编
│   ├── 动态联编
│   └── 基类指针 / 引用
│
├── 抽象基类
│   └── 纯虚函数
│
└── 继承与动态内存
    ├── 析构函数
    ├── 复制构造函数
    └── 赋值运算符
```

---

## 13.47 基类指针与虚函数总结

```text
Dog dog;
Animal * ptr = &dog;
```

此时：

```text
ptr 的声明类型
    ↓
Animal*

ptr 指向的实际对象
    ↓
Dog
```

调用：

```cpp
ptr->Eat();
```

如果 `Eat()` 非虚：

```text
Animal::Eat()
```

调用：

```cpp
ptr->Sound();
```

如果 `Sound()` 是虚函数：

```text
Dog::Sound()
```

因此可以记忆：

> 调谁看声明，执行看虚实。

---

## 13.48 三句话理解多态

```text
向上自动转
    ↓
派生对象的地址可以直接给基类指针 / 引用

调谁看声明
    ↓
基类指针能调用的方法必须在基类中声明过

执行看虚实
    ↓
非虚函数看指针类型
虚函数看对象实际类型
```

这三句话描述了 C++ 运行时多态的基本条件：

> 用基类的接口，表达派生类的行为。

---

## 13.49 `public`、`protected`、`private` 访问总结

```text
             外部       派生类       本类
public        ✓          ✓           ✓
protected     ✗          ✓           ✓
private       ✗          ✗           ✓
```

继承方式进一步决定基类的 `public` 和 `protected` 成员在派生类中的访问级别：

```text
公有继承
public    → public
protected → protected

保护继承
public    → protected
protected → protected

私有继承
public    → private
protected → private
```

基类的 `private` 成员始终不能被派生类直接访问。

---

## 13.50 抽象基类总结

```text
抽象基类 ABC
    ↓
至少包含一个纯虚函数
    ↓
不能创建该类对象
    ↓
可以创建派生类对象
    ↓
通过基类指针 / 引用使用
    ↓
实现统一接口和多态
```

例如：

```cpp
class Animal
{
public:
    virtual void Sound() = 0;
};

class Dog : public Animal
{
public:
    void Sound() override
    {
        std::cout << "Dog barking";
    }
};
```

使用：

```cpp
Animal * ptr = new Dog;
ptr->Sound();
delete ptr;
```

此时基类应该具有虚析构函数。

---

## 13.51 本章核心思想

第13章的核心是：

> **通过继承建立类之间的层次关系，通过虚函数和基类指针 / 引用实现运行时多态。**

可以概括为：

```text
基类
 ↓
定义通用接口
 ↓
派生类
 ↓
继承并扩展功能
 ↓
虚函数
 ↓
实现不同派生类的不同具体行为
 ↓
基类指针 / 引用
 ↓
统一使用不同派生类对象
```

继承主要解决：

```text
代码重用
+
类型关系
+
接口统一
+
多态
```

---

## 13.52 本章重点记忆

```text
基类
    ↓
Base

派生类
    ↓
Derived

公有继承
    ↓
is-a

派生对象
    ↓
可以自动转换为基类指针 / 引用

非虚函数
    ↓
静态联编
    ↓
看指针 / 引用类型

虚函数
    ↓
动态联编
    ↓
看实际对象类型

多态基类
    ↓
通常应该有虚析构函数

纯虚函数
    ↓
virtual func() = 0

抽象类
    ↓
不能创建对象

protected
    ↓
外部不可访问
    ↓
派生类可以访问

private
    ↓
派生类不能直接访问
```

---

## 13.53 第13章整体关系

```text
                     类继承
                       │
            ┌──────────┴──────────┐
            │                     │
            ↓                     ↓
          继承                   多态
            │                     │
      ┌─────┼─────┐          ┌────┴────┐
      ↓     ↓     ↓          ↓         ↓
   public protected private  虚函数    抽象类
      │                     │
      ↓                     ↓
    is-a                动态联编
      │                     │
      └──────────┬──────────┘
                 ↓
            基类接口
                 ↓
         基类指针 / 引用
                 ↓
            派生类行为
```

第13章最终要建立的思维模型是：

```text
基类
 ↓
抽象出共同特征
 ↓
派生类
 ↓
增加或重新定义行为
 ↓
虚函数
 ↓
通过基类接口调用
 ↓
运行时表现出不同的派生类行为
```