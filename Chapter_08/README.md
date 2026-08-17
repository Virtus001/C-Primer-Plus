# 第8章 函数探幽

## 8.1 内联函数

内联函数使用 `inline`：

```cpp
inline int square(int x)
{
    return x * x;
}
```

内联请求编译器考虑将函数调用展开，以减少函数调用开销。

但 `inline` 只是请求，并不是强制要求。

---

## 8.2 引用变量

引用是某个对象的别名：

```cpp
int value = 10;

int & ref = value;
```

修改：

```cpp
ref = 20;
```

会同时修改：

```cpp
value
```

---

## 8.3 引用的特点

引用必须在定义时初始化：

```cpp
int & ref = value;
```

之后不能让同一个引用改为引用另一个对象。

可以理解为：

```text
value
 ↑
 │
ref
```

---

## 8.4 引用作为函数参数

引用参数：

```cpp
void swap(int & a, int & b)
{
    int temp = a;
    a = b;
    b = temp;
}
```

调用：

```cpp
swap(x, y);
```

函数可以直接修改调用者的对象。

---

## 8.5 const 引用

可以使用：

```cpp
const int & ref = value;
```

常用于函数参数：

```cpp
void show(const std::string & str)
{
}
```

优点：

```text
避免复制
+
不能通过引用修改对象
```

---

## 8.6 引用与结构

结构可以通过引用传递：

```cpp
void show(const Person & person)
{
}
```

---

## 8.7 引用与类对象

类对象也可以使用引用：

```cpp
void show(const MyClass & obj)
{
}
```

这样可以避免复制整个对象。

---

## 8.8 对象、继承和引用

基类引用可以引用派生类对象：

```cpp
Derived d;

Base & ref = d;
```

这是 C++ 多态的重要基础。

---

## 8.9 何时使用引用参数

常见选择：

```text
小型基础类型
    ↓
通常值传递

需要修改实参
    ↓
非 const 引用

大型对象且不修改
    ↓
const 引用
```

---

## 8.10 默认参数

函数参数可以提供默认值：

```cpp
void show(int a, int b = 10)
{
}
```

调用：

```cpp
show(5);
```

等价于：

```cpp
show(5, 10);
```

默认参数必须从参数列表的右侧开始。

---

## 8.11 函数重载

同一个作用域中，可以定义多个同名函数，只要参数列表不同：

```cpp
void show(int x);
void show(double x);
void show(int x, int y);
```

调用时编译器根据参数匹配合适的函数。

---

## 8.12 重载不能仅靠返回类型区分

下面不能构成合法重载：

```cpp
int show(int);
double show(int);
```

因为参数列表完全相同。

函数重载主要依据函数参数列表。

---

## 8.13 函数模板

函数模板用于编写与类型无关的通用函数：

```cpp
template <class T>
T max(T a, T b)
{
    return a > b ? a : b;
}
```

使用：

```cpp
int a = max(3, 5);
double b = max(3.2, 4.1);
```

---

## 8.14 模板参数

模板参数：

```cpp
template <class T>
```

表示 `T` 是一个类型参数。

也可以使用：

```cpp
template <typename T>
```

两者在这里作用相同。

---

## 8.15 重载模板

可以定义多个模板版本：

```cpp
template <class T>
void show(T value)
{
}

template <class T>
void show(T a, T b)
{
}
```

---

## 8.16 模板的局限

模板通常要求类型支持模板内部使用的操作。

例如：

```cpp
return a > b ? a : b;
```

那么 `T` 类型需要支持 `>` 运算。

---

## 8.17 显式具体化

可以为特定类型提供专门实现。

```cpp
template <>
const char * max<const char *>(const char * a, const char * b)
{
    // ...
}
```

这样可以针对特定类型改变模板行为。

---

## 8.18 本章核心思想

```text
函数高级特性
│
├── inline
├── 引用
├── const 引用
├── 默认参数
├── 函数重载
└── 函数模板
```

重点掌握：

* 内联函数
* 引用变量
* 引用参数
* `const` 引用
* 引用与对象
* 引用与继承
* 默认参数
* 函数重载
* 函数模板
* 模板参数
* 模板重载
* 模板局限
* 显式具体化