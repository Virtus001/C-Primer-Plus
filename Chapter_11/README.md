# 第11章 使用类

## 11.1 运算符重载

运算符重载（Operator Overloading）允许为自定义类型重新定义运算符的行为。

例如：

```cpp
Time t1(2, 30);
Time t2(1, 45);

Time t3 = t1 + t2;
```

这里的：

```cpp
t1 + t2
```

本质上是在调用重载后的 `operator+()`。

运算符重载的核心思想：

```text
普通类型
    ↓
运算符
    ↓
编译器规定的行为

自定义类型
    ↓
运算符重载
    ↓
自己定义运算符行为
```

---

## 11.2 运算符函数

运算符重载通过定义特殊的运算符函数实现。

基本形式：

```cpp
返回类型 operator运算符(参数列表);
```

例如：

```cpp
Time operator+(const Time & t) const;
```

其中：

```cpp
operator+
```

表示重载 `+` 运算符。

调用：

```cpp
t1 + t2
```

相当于：

```cpp
t1.operator+(t2);
```

---

## 11.3 可以重载的运算符

C++ 中大多数运算符都可以重载，例如：

```text
+
-
*
/
%
==
!=
<
>
<=
>=
=
[]
()
->
++
--
<<
>>
```

但是有一些运算符不能重载，例如：

```text
.
.*
::
?:
sizeof
typeid
```

运算符重载不能改变运算符本身的基本语法规则。

---

## 11.4 运算符重载的限制

运算符重载不能：

- 创建新的运算符
- 改变运算符的优先级
- 改变运算符的结合性
- 改变运算符操作数的个数
- 让运算符作用于完全没有类或枚举类型参与的操作数

例如：

```cpp
int operator+(int a, int b);
```

这种方式是不允许的，因为两个操作数都是内置类型。

至少需要有一个操作数属于自定义类型。

---

## 11.5 成员函数形式的运算符重载

运算符可以作为类的成员函数进行重载。

例如：

```cpp
class Time
{
public:
    Time operator+(const Time & t) const;
};
```

调用：

```cpp
Time t3 = t1 + t2;
```

相当于：

```cpp
Time t3 = t1.operator+(t2);
```

成员函数形式中：

```text
左操作数
    ↓
调用成员函数的对象

右操作数
    ↓
函数参数
```

因此：

```cpp
t1 + t2
```

对应：

```cpp
t1.operator+(t2);
```

---

## 11.6 非成员函数形式的运算符重载

运算符重载也可以使用普通函数实现：

```cpp
Time operator+(const Time & t1, const Time & t2);
```

调用方式仍然是：

```cpp
Time t3 = t1 + t2;
```

此时相当于：

```cpp
operator+(t1, t2);
```

---

## 11.7 成员函数与非成员函数的区别

成员函数：

```cpp
t1 + t2
```

等价于：

```cpp
t1.operator+(t2);
```

非成员函数：

```cpp
Time operator+(const Time & t1, const Time & t2);
```

则：

```cpp
t1 + t2
```

等价于：

```cpp
operator+(t1, t2);
```

可以理解为：

```text
成员函数
左操作数 → this
右操作数 → 参数

非成员函数
左操作数 → 第一个参数
右操作数 → 第二个参数
```

---

## 11.8 `operator=` 赋值运算符

赋值运算符可以进行重载：

```cpp
class String
{
public:
    String & operator=(const String & s);
};
```

调用：

```cpp
a = b;
```

相当于：

```cpp
a.operator=(b);
```

赋值运算符通常返回：

```cpp
String &
```

这样可以支持连续赋值：

```cpp
a = b = c;
```

---

## 11.9 `operator<<` 和 `operator>>`

输出运算符：

```text
<<
```

输入运算符：

```text
>>
```

经常用于重载类对象的输入输出。

例如：

```cpp
std::ostream & operator<<(std::ostream & os, const ClassName & obj);
```

以及：

```cpp
std::istream & operator>>(std::istream & is, ClassName & obj);
```

这样就可以：

```cpp
std::cout << obj;
std::cin >> obj;
```

---

## 11.10 为什么 `<<` 和 `>>` 通常使用非成员函数

考虑：

```cpp
std::cout << obj;
```

左操作数是：

```cpp
std::cout
```

类型是：

```cpp
std::ostream
```

而不是自定义类。

因此通常使用非成员函数：

```cpp
std::ostream & operator<<(std::ostream & os, const ClassName & obj);
```

这样：

```cpp
cout << obj;
```

可以理解为：

```cpp
operator<<(cout, obj);
```

---

## 11.11 运算符重载中的 `const`

如果运算符函数不会修改当前对象，应该声明为 `const`。

例如：

```cpp
class Time
{
public:
    Time operator+(const Time & t) const;
};
```

最后的：

```cpp
const
```

表示当前成员函数不会修改调用它的对象。

---

## 11.12 返回对象还是引用

运算符重载的返回类型应该根据运算符的语义决定。

例如：

```cpp
Time operator+(const Time & t) const;
```

`+` 通常产生一个新的对象，因此返回对象。

而赋值：

```cpp
Time & operator=(const Time & t);
```

通常返回当前对象的引用。

可以理解为：

```text
+
↓
产生新对象
↓
通常返回对象

=
↓
修改当前对象
↓
通常返回当前对象的引用
```

---

## 11.13 友元函数

友元函数（Friend Function）虽然不是类的成员函数，但可以访问类的 `private` 和 `protected` 成员。

声明方式：

```cpp
class ClassName
{
    friend void show(ClassName & obj);
};
```

然后可以定义：

```cpp
void show(ClassName & obj)
{
    // 可以访问 ClassName 的 private 成员
}
```

---

## 11.14 友元函数的特点

友元函数：

- 不是类的成员函数
- 可以访问类的 `private` 成员
- 可以访问类的 `protected` 成员
- 不通过对象调用
- 不属于继承体系中的成员函数
- 需要在类中使用 `friend` 声明

例如：

```cpp
class Time
{
private:
    int hours;

public:
    friend void show(const Time & t);
};
```

调用：

```cpp
show(t);
```

而不是：

```cpp
t.show();
```

---

## 11.15 友元函数与运算符重载

友元函数经常用于运算符重载。

例如：

```cpp
class Time
{
private:
    int hours;
    int minutes;

public:
    friend Time operator+(const Time & t1, const Time & t2);
};
```

定义：

```cpp
Time operator+(const Time & t1, const Time & t2)
{
    Time sum;

    sum.hours = t1.hours + t2.hours;
    sum.minutes = t1.minutes + t2.minutes;

    return sum;
}
```

这样既可以使用：

```cpp
t1 + t2
```

又可以直接访问类的私有数据。

---

## 11.16 一元运算符重载

一元运算符只有一个操作数。

例如：

```text
-
++
--
!
~
```

例如：

```cpp
Time Time::operator-() const
{
    Time t;

    t.hours = -hours;
    t.minutes = -minutes;

    return t;
}
```

使用：

```cpp
Time t2 = -t1;
```

---

## 11.17 二元运算符重载

二元运算符有两个操作数。

例如：

```text
+
-
*
/
==
<
>
```

成员函数形式：

```cpp
Time operator+(const Time & t) const;
```

使用：

```cpp
t1 + t2;
```

其中：

```text
t1 → 当前对象
t2 → 参数
```

---

## 11.18 自增运算符重载

自增运算符：

```text
++
```

同时存在：

```cpp
++obj;
```

和：

```cpp
obj++;
```

为了区分前缀和后缀形式，后缀版本使用一个无意义的 `int` 参数：

```cpp
ClassName & operator++();       // 前缀
ClassName operator++(int);      // 后缀
```

---

## 11.19 前缀 `++` 和后缀 `++`

前缀：

```cpp
++obj;
```

通常先增加对象，再返回对象。

后缀：

```cpp
obj++;
```

通常先保存原值，再增加对象，最后返回原值。

因此：

```cpp
ClassName & operator++();
```

和：

```cpp
ClassName operator++(int);
```

通过参数列表进行区分。

---

## 11.20 向量类与运算符重载

向量类可以使用：

```text
x 分量
y 分量
大小
方向
```

表示二维向量。

例如：

```text
(x, y)
```

可以重载：

```text
+
-
*
```

等运算符，使类对象能够像普通数学向量一样进行运算。

---

## 11.21 向量的加法

两个向量：

```text
A = (x1, y1)
B = (x2, y2)
```

相加：

```text
A + B
=
(x1 + x2, y1 + y2)
```

可以实现：

```cpp
Vector operator+(const Vector & v) const;
```

这样：

```cpp
Vector c = a + b;
```

更加符合数学表达习惯。

---

## 11.22 自动类型转换

类对象之间或者基本类型与类对象之间，可以发生某些自动类型转换。

例如：

```cpp
class Stonewt
{
public:
    Stonewt(double lbs);
};
```

如果构造函数允许单个参数：

```cpp
Stonewt(double lbs);
```

那么：

```cpp
Stonewt stone = 275;
```

可以发生：

```text
int
 ↓
double
 ↓
Stonewt
```

的转换。

---

## 11.23 转换构造函数

能够通过一个参数调用的构造函数，可以承担类型转换的作用。

例如：

```cpp
class Stonewt
{
public:
    Stonewt(double lbs);
};
```

那么：

```cpp
Stonewt stone = 275;
```

可以隐式转换。

也可以：

```cpp
Stonewt stone(275);
```

直接构造。

因此：

> 单参数构造函数可能同时具有构造函数和类型转换函数的作用。

---

## 11.24 `explicit` 防止隐式转换

如果不希望构造函数参与隐式类型转换，可以使用：

```cpp
explicit
```

例如：

```cpp
class Stonewt
{
public:
    explicit Stonewt(double lbs);
};
```

此时：

```cpp
Stonewt stone(275);
```

仍然可以。

但是：

```cpp
Stonewt stone = 275;
```

不再允许隐式转换。

---

## 11.25 类型转换的方向

如果存在：

```cpp
class Stonewt
{
public:
    Stonewt(double lbs);
};
```

表示：

```text
double
  ↓
Stonewt
```

可以通过转换构造函数完成。

如果类中定义：

```cpp
operator double() const;
```

则表示：

```text
Stonewt
  ↓
double
```

可以通过转换函数完成。

因此：

```text
基本类型 → 类
    ↓
转换构造函数

类 → 基本类型
    ↓
转换函数
```

---

## 11.26 转换函数

转换函数允许将类对象转换为其他类型。

基本形式：

```cpp
operator type() const;
```

例如：

```cpp
class Stonewt
{
public:
    operator double() const;
};
```

可以：

```cpp
Stonewt stone;

double value = stone;
```

---

## 11.27 转换函数的特点

转换函数：

- 必须是成员函数
- 不能指定返回类型
- 不能有参数
- 通常声明为 `const`
- 可以将类对象转换为其他类型

例如：

```cpp
operator double() const;
```

注意不能写：

```cpp
double operator double() const;
```

因为转换函数本身已经通过：

```cpp
operator double
```

指定目标类型。

---

## 11.28 转换构造函数与转换函数

两者方向相反：

```text
转换构造函数：

其他类型
    ↓
类对象
```

例如：

```cpp
Stonewt(double);
```

而：

```text
转换函数：

类对象
    ↓
其他类型
```

例如：

```cpp
operator double() const;
```

可以总结为：

```text
T → Class
    ↓
转换构造函数

Class → T
    ↓
转换函数
```

---

## 11.29 类型转换的二义性

如果一个类同时提供多个转换方式，编译器可能无法确定应该使用哪一种转换。

例如：

```cpp
class Example
{
public:
    operator int() const;
    operator double() const;
};
```

如果：

```cpp
Example obj;

long x = obj;
```

可能存在多种转换路径。

因此使用转换函数时要注意避免产生二义性。

---

## 11.30 `static_cast`

可以使用显式类型转换明确指定转换方式：

```cpp
double value = static_cast<double>(stone);
```

这样可以明确告诉编译器：

> 将 `stone` 转换为 `double`。

显式转换通常比依赖复杂的隐式转换更加清晰。

---

## 11.31 运算符重载与类型转换结合

运算符重载和类型转换可以结合使用。

例如：

```cpp
class Stonewt
{
public:
    Stonewt(double lbs);
    operator double() const;
};
```

那么：

```text
double
 ↓
Stonewt
```

可以通过转换构造函数完成。

而：

```text
Stonewt
 ↓
double
```

可以通过转换函数完成。

这样类对象就可以与其他类型进行某些运算。

---

## 11.32 本章知识结构

```text
第11章
│
├── 运算符重载
│   │
│   ├── 成员函数
│   │
│   ├── 非成员函数
│   │
│   ├── 一元运算符
│   │
│   ├── 二元运算符
│   │
│   ├── ++ 前缀/后缀
│   │
│   └── << / >>
│
├── 友元
│   │
│   ├── 友元函数
│   │
│   └── 友元与运算符重载
│
└── 类型转换
    │
    ├── 转换构造函数
    │
    ├── 转换函数
    │
    ├── 隐式转换
    │
    ├── explicit
    │
    └── static_cast
```

---

## 11.33 成员函数与非成员函数总结

| 特征 | 成员函数 | 非成员函数 |
|:---:|:---:|:---:|
| 是否属于类 | 是 | 否 |
| 是否有 `this` 指针 | 是 | 否 |
| 是否可以直接访问 `private` | 是 | 否 |
| 是否可以通过 `friend` 访问 `private` | 不需要 | 可以 |
| 左操作数是否通常是当前类对象 | 是 | 不一定 |
| `<<` / `>>` | 通常不适合 | 通常使用 |

---

## 11.34 友元函数总结

```text
友元函数
    ↓
不是成员函数
    ↓
没有 this 指针
    ↓
可以访问 private / protected
    ↓
常用于非成员运算符重载
```

---

## 11.35 运算符重载总结

```text
运算符重载
     │
     ├── 成员函数
     │      ↓
     │   obj.operator+(x)
     │
     └── 非成员函数
            ↓
         operator+(obj, x)
```

对于：

```cpp
obj1 + obj2
```

可以理解为：

```text
成员函数：
obj1.operator+(obj2)

非成员函数：
operator+(obj1, obj2)
```

---

## 11.36 类型转换总结

```text
              类型转换
                 │
        ┌────────┴────────┐
        │                 │
        ↓                 ↓
其他类型 → 类          类 → 其他类型
        │                 │
        ↓                 ↓
转换构造函数            转换函数
        │                 │
        ↓                 ↓
Stonewt(double)     operator double()
```

---

## 11.37 本章容易混淆的概念

### `operator+`

```cpp
Time operator+(const Time & t) const;
```

表示：

> 重载 `+` 运算符。

### `operator=`

```cpp
Time & operator=(const Time & t);
```

表示：

> 重载赋值运算符。

### `operator double`

```cpp
operator double() const;
```

表示：

> 将当前类对象转换为 `double`。

### `friend`

```cpp
friend void show(const Time & t);
```

表示：

> `show()` 不是成员函数，但拥有访问类私有成员的权限。

---

## 11.38 本章核心思想

第11章是在类和对象的基础上，进一步让自定义类表现得更加像内置类型。

主要通过：

```text
运算符重载
    ↓
让对象可以使用 + - * / == 等运算符

友元函数
    ↓
让非成员函数能够访问类内部数据

类型转换
    ↓
让类对象与其他类型进行转换
```

最终目标是：

> 让自定义类具有自然、直观、符合使用习惯的操作方式。

例如：

```cpp
Time t1;
Time t2;

Time t3 = t1 + t2;
```

相比：

```cpp
Time t3 = t1.add(t2);
```

运算符重载可以使类的使用方式更加自然。

---

## 11.39 本章重点记忆

```text
运算符重载
    ↓
operator 运算符

成员运算符函数
    ↓
左操作数是 this
    ↓
右操作数是参数

非成员运算符函数
    ↓
操作数全部作为参数

友元函数
    ↓
不是成员
    ↓
可以访问 private / protected

转换构造函数
    ↓
其他类型 → 类对象

转换函数
    ↓
类对象 → 其他类型

explicit
    ↓
阻止不希望发生的隐式转换
```

本章的核心可以概括为：

```text
类
│
├── 运算符重载
│   ↓
│   让对象能够使用运算符
│
├── 友元函数
│   ↓
│   让非成员函数访问类内部数据
│
└── 类型转换
    ↓
    实现类对象与其他类型之间的转换
```

通过本章，可以进一步理解：

```text
自定义类型
    ↓
不仅可以保存数据
    ↓
还可以定义自己的运算规则
    ↓
还可以参与类型转换
    ↓
最终表现得像 C++ 内置类型一样自然
```