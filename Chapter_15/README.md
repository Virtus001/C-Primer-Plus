# 第15章 友元、异常和其他

## 15.1 友元

友元（Friend）允许一个类或函数访问另一个类的 `private` 和 `protected` 成员。

友元不是类的成员函数，但可以访问类的私有成员。

---

## 15.2 友元函数

在类中使用 `friend` 声明函数：

```cpp
class Example
{
private:
    int value;

public:
    friend void show(const Example & obj);
};
```

类外定义：

```cpp
void show(const Example & obj)
{
    cout << obj.value << endl;
}
```

### 特点

* 友元函数不是类的成员函数
* 但是可以访问类的 `private` 和 `protected` 成员
* 需要在类中使用 `friend` 声明
* 友元关系是由类主动授予的访问权限

---

## 15.3 为什么需要友元函数

有些操作从逻辑上并不属于某个对象，但又需要访问类的私有数据。

典型应用：

* 重载二元运算符
* 不同类之间的数据访问
* 需要同时访问多个对象私有成员的操作

---

## 15.4 友元函数与成员函数

成员函数：

```text
属于类
    ↓
通过对象调用
    ↓
可以直接访问类的私有成员
```

友元函数：

```text
不属于类
    ↓
普通函数
    ↓
由类授予访问权限
    ↓
可以访问类的私有成员
```

---

## 15.5 友元运算符重载

某些运算符重载适合定义为友元函数。

例如：

```cpp
class Example
{
private:
    int value;

public:
    friend Example operator+(const Example & a,
                             const Example & b);
};
```

类外定义：

```cpp
Example operator+(const Example & a,
                  const Example & b)
{
    Example result;

    result.value = a.value + b.value;

    return result;
}
```

---

## 15.6 友元类

一个类可以将另一个类声明为自己的友元类：

```cpp
class B;

class A
{
    friend class B;
};
```

这样 `B` 的成员函数可以访问 `A` 的私有成员。

### 注意

友元关系不是相互的。

如果：

```text
A 是 B 的友元
```

并不意味着：

```text
B 是 A 的友元
```

---

## 15.7 友元成员函数

也可以只将另一个类中的某一个成员函数声明为友元，而不是让整个类成为友元。

```cpp
friend void B::show();
```

这种方式可以比友元类提供更精细的访问控制。

---

# 15.8 友元关系的特点

需要注意：

### 友元关系不是继承关系

```text
friend ≠ inheritance
```

### 友元关系不是成员关系

友元函数并不属于当前类。

### 友元关系不会自动传递

如果：

```text
A 是 B 的友元
B 是 C 的友元
```

不能因此得到：

```text
A 是 C 的友元
```

### 友元关系不会自动继承

基类的友元不会自动成为派生类的友元。

---

# 15.9 异常处理

异常（Exception）用于处理程序运行过程中出现的异常情况。

C++ 使用：

```text
try
throw
catch
```

组成异常处理机制。

基本结构：

```cpp
try
{
    // 可能产生异常的代码
}
catch (...)
{
    // 处理异常
}
```

---

# 15.10 `throw`

使用 `throw` 抛出异常：

```cpp
throw 10;
```

也可以抛出对象：

```cpp
throw runtime_error("Error");
```

异常可以是不同类型的数据或对象。

---

# 15.11 `try`

将可能产生异常的代码放入 `try` 块：

```cpp
try
{
    if (value < 0)
    {
        throw value;
    }
}
```

如果发生异常，程序会寻找能够处理该异常的 `catch`。

---

# 15.12 `catch`

使用 `catch` 捕获异常：

```cpp
try
{
    throw 10;
}
catch (int value)
{
    cout << value << endl;
}
```

`catch` 的参数类型需要与抛出的异常类型匹配。

---

# 15.13 多个 `catch`

一个 `try` 可以对应多个 `catch`：

```cpp
try
{
    // ...
}
catch (int value)
{
    // ...
}
catch (double value)
{
    // ...
}
catch (const char * str)
{
    // ...
}
```

程序会寻找匹配的处理器。

---

# 15.14 `catch (...)`

可以使用：

```cpp
catch (...)
{
    // ...
}
```

捕获任何类型的异常。

它通常用于最后的兜底处理。

例如：

```cpp
try
{
    // ...
}
catch (int value)
{
    // ...
}
catch (...)
{
    // 处理其他类型异常
}
```

因此：

```text
具体类型 catch
        ↓
通用 catch(...)
```

通常更合理。

---

# 15.15 异常传播

如果当前函数没有处理异常，异常可以沿着函数调用链向上传播。

例如：

```text
main()
  ↓
functionA()
  ↓
functionB()
  ↓
throw
```

如果 `functionB()` 没有处理异常：

```text
functionB()
    ↓
functionA()
    ↓
main()
```

异常会继续向上寻找匹配的 `catch`。

---

# 15.16 栈展开

当异常离开一个函数时，该函数中的局部对象会被销毁。

这个过程称为：

> 栈展开（Stack Unwinding）

例如：

```text
functionA()
    ↓
创建局部对象
    ↓
调用 functionB()
    ↓
发生异常
    ↓
退出 functionB()
    ↓
销毁局部对象
    ↓
异常继续向上传播
```

这也是 C++ RAII 机制能够与异常安全结合的重要原因。

---

# 15.17 异常规范

早期 C++ 支持异常规范，用于说明函数可能抛出哪些异常。

例如：

```cpp
void function() throw(int);
```

表示函数可能抛出 `int` 类型异常。

不过这种传统异常规范已经被废弃，不应该用于现代 C++ 代码。

本章学习它主要是为了理解 C++ 异常机制的发展。

---

# 15.18 `noexcept`

现代 C++ 使用 `noexcept` 表示函数不会抛出异常：

```cpp
void function() noexcept;
```

`noexcept` 是 C++11 引入的重要特性。

---

# 15.19 标准异常

C++ 标准库提供了异常类体系。

常见基类：

```cpp
std::exception
```

例如：

```cpp
#include <stdexcept>
```

常见异常类：

| 异常类                | 含义     |
| ------------------ | ------ |
| `exception`        | 标准异常基类 |
| `logic_error`      | 逻辑错误   |
| `runtime_error`    | 运行时错误  |
| `out_of_range`     | 越界     |
| `invalid_argument` | 无效参数   |
| `domain_error`     | 域错误    |
| `length_error`     | 长度错误   |

---

# 15.20 `what()`

标准异常类通常提供：

```cpp
what()
```

用于获取异常描述信息。

例如：

```cpp
catch (const exception & e)
{
    cout << e.what() << endl;
}
```

---

# 15.21 自定义异常

可以通过继承标准异常类创建自己的异常类型。

例如：

```cpp
class MyException : public exception
{
public:
    const char * what() const noexcept override
    {
        return "My exception";
    }
};
```

然后：

```cpp
throw MyException();
```

捕获：

```cpp
catch (const exception & e)
{
    cout << e.what() << endl;
}
```

---

# 15.22 异常处理的基本流程

```text
可能发生错误
      ↓
    throw
      ↓
    try
      ↓
寻找匹配的 catch
      ↓
   处理异常
      ↓
继续执行
```

如果当前函数没有处理：

```text
当前函数
   ↓
调用者
   ↓
调用者的调用者
   ↓
...
   ↓
找到 catch
```

---

# 15.23 RTTI

RTTI（Run-Time Type Identification）即：

> 运行时类型识别

它允许程序在运行时判断对象的实际类型。

C++ RTTI 主要涉及：

```text
dynamic_cast
typeid
type_info
```

---

# 15.24 `dynamic_cast`

`dynamic_cast` 用于在具有多态性质的类层次结构中进行安全的类型转换。

例如：

```cpp
Base * ptr = new Derived;

Derived * p = dynamic_cast<Derived *>(ptr);
```

如果转换成功：

```text
p != nullptr
```

如果转换失败：

```text
p == nullptr
```

---

# 15.25 `dynamic_cast` 与多态

通常要求基类具有虚函数，使其成为多态基类。

例如：

```cpp
class Base
{
public:
    virtual ~Base() {}
};
```

然后：

```cpp
Base * ptr = new Derived;

Derived * derived =
    dynamic_cast<Derived *>(ptr);
```

---

# 15.26 `dynamic_cast` 的安全性

与传统的强制类型转换相比，`dynamic_cast` 会在运行时检查类型关系。

例如：

```cpp
Derived * p =
    dynamic_cast<Derived *>(basePtr);
```

如果实际对象不是 `Derived` 类型：

```cpp
p == nullptr
```

因此适合用于需要运行时类型检查的场景。

---

# 15.27 `typeid`

`typeid` 可以获取表达式或类型的运行时类型信息。

例如：

```cpp
typeid(value)
```

可以得到一个 `type_info` 对象。

---

# 15.28 `type_info`

`type_info` 用于表示类型信息。

常见操作：

```cpp
typeid(value).name();
```

可以获取类型名称。

也可以比较两个类型：

```cpp
typeid(a) == typeid(b)
```

---

# 15.29 RTTI 的基本关系

```text
RTTI
 │
 ├── dynamic_cast
 │      ↓
 │   运行时安全类型转换
 │
 ├── typeid
 │      ↓
 │   获取运行时类型信息
 │
 └── type_info
        ↓
     描述类型信息
```

---

# 15.30 类型转换

C++ 提供多种类型转换方式。

传统方式：

```cpp
(type) value
```

C++ 风格类型转换：

```text
static_cast
dynamic_cast
const_cast
reinterpret_cast
```

---

# 15.31 `static_cast`

`static_cast` 用于编译期间可以确定的类型转换。

例如：

```cpp
double value = 3.14;

int number = static_cast<int>(value);
```

常见用途：

* 数值类型转换
* 基类与派生类之间的某些转换
* 明确表达程序员的转换意图

---

# 15.32 `dynamic_cast`

`dynamic_cast` 主要用于多态类层次结构中的运行时类型检查。

```cpp
Derived * p =
    dynamic_cast<Derived *>(basePtr);
```

与 `static_cast` 的区别：

```text
static_cast
    ↓
主要进行编译期检查

dynamic_cast
    ↓
需要运行时类型检查
```

---

# 15.33 `const_cast`

`const_cast` 用于修改类型的 `const` / `volatile` 属性。

例如：

```cpp
const int value = 10;

int * p =
    const_cast<int *>(&value);
```

但需要注意：

> 去掉 `const` 并不意味着原来的对象就一定可以安全修改。

如果对象本身就是 `const`，通过去掉 `const` 后修改它可能导致未定义行为。

---

# 15.34 `reinterpret_cast`

`reinterpret_cast` 用于进行低层次的类型重新解释。

例如：

```cpp
long value = 10;

int * p =
    reinterpret_cast<int *>(&value);
```

这种转换非常底层，需要谨慎使用。

---

# 15.35 四种 C++ 类型转换

| 转换                 | 主要用途                       |
| ------------------ | -------------------------- |
| `static_cast`      | 常规、编译期类型转换                 |
| `dynamic_cast`     | 多态体系中的运行时类型转换              |
| `const_cast`       | 添加或移除 `const` / `volatile` |
| `reinterpret_cast` | 底层类型重新解释                   |

可以简单理解为：

```text
static_cast
    ↓
正常类型转换

dynamic_cast
    ↓
运行时多态类型转换

const_cast
    ↓
调整 const 属性

reinterpret_cast
    ↓
低层次重新解释
```

---

# 15.36 类转换

类对象之间也可以进行类型转换。

例如：

```text
Derived
   ↑
Base
```

派生类对象可以转换为基类对象。

这种转换通常是安全的：

```cpp
Base * ptr = new Derived;
```

因为：

```text
Derived 是一种 Base
```

---

# 15.37 基类指针与派生类对象

多态中经常出现：

```cpp
Base * ptr = new Derived;
```

此时：

```text
ptr 的静态类型 → Base *
对象的实际类型 → Derived
```

这两个概念需要区分。

```text
静态类型
    ↓
编译时确定

动态类型
    ↓
运行时实际对象类型
```

RTTI 正是用来处理这种运行时类型信息的。

---

# 15.38 异常与对象

异常通常应该使用对象表示。

例如：

```cpp
throw runtime_error("error");
```

而不是简单抛出一个数字：

```cpp
throw 1;
```

使用异常类可以携带更多错误信息，并且能够建立异常类型体系。

---

# 15.39 异常处理的优点

异常机制可以将：

```text
正常程序逻辑
```

与：

```text
错误处理逻辑
```

分离。

例如：

```cpp
try
{
    // 正常操作
}
catch (const exception & e)
{
    // 错误处理
}
```

这样可以避免在程序的每一层都使用大量错误返回值进行判断。

---

# 15.40 异常处理中的资源管理

异常发生时，程序可能提前离开当前作用域。

因此资源管理必须依靠对象生命周期。

例如：

```text
创建资源
   ↓
创建对象
   ↓
发生异常
   ↓
离开作用域
   ↓
自动调用析构函数
```

这与 C++ 的 RAII 思想密切相关。

---

# 15.41 本章常用头文件

| 头文件             | 主要内容                      |
| --------------- | ------------------------- |
| `<exception>`   | `exception`               |
| `<stdexcept>`   | 标准运行时异常和逻辑异常              |
| `<typeinfo>`    | RTTI、`type_info`、`typeid` |
| `<type_traits>` | 类型特征相关工具                  |

---

# 15.42 本章核心知识

第 15 章主要学习：

* 友元函数
* 友元类
* 友元成员函数
* 友元运算符重载
* 友元关系的特点
* 异常处理
* `try`
* `throw`
* `catch`
* `catch(...)`
* 异常传播
* 栈展开
* 标准异常
* `exception`
* `runtime_error`
* `logic_error`
* `what()`
* 自定义异常
* `noexcept`
* RTTI
* `dynamic_cast`
* `typeid`
* `type_info`
* C++ 四种类型转换
* `static_cast`
* `dynamic_cast`
* `const_cast`
* `reinterpret_cast`
* 静态类型与动态类型
* 异常与 RAII

---

# 15.43 本章核心关系

```text
                  第15章
                     │
          ┌──────────┼──────────┐
          │          │          │
          ↓          ↓          ↓
         友元       异常        RTTI
          │          │          │
          │          │          ├── dynamic_cast
          │          │          ├── typeid
          │          │          └── type_info
          │          │
          │          ├── try
          │          ├── throw
          │          ├── catch
          │          └── exception
          │
          ├── 友元函数
          ├── 友元类
          └── 友元成员函数
```

---

# 15.44 本章最重要的思想

第 15 章的内容比较分散，但核心可以归纳为三个方向：

### 1. 友元——控制类之间的访问权限

```text
private / protected
        ↓
       friend
        ↓
允许特定外部函数或类访问
```

### 2. 异常——将错误处理与正常逻辑分离

```text
正常执行
    ↓
发现异常
    ↓
throw
    ↓
寻找 catch
    ↓
处理异常
```

### 3. RTTI——运行时判断对象的实际类型

```text
基类指针
    ↓
实际对象
    ↓
运行时类型信息
    ↓
dynamic_cast / typeid
```

因此，本章实际上是在继续完善 C++ 的**面向对象编程能力**：

```text
类
 ↓
继承
 ↓
多态
 ↓
友元
 ↓
异常
 ↓
运行时类型识别
 ↓
更加完整的 C++ 对象模型
```
