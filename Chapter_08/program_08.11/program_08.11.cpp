// funtemp.cpp -- using a function template
#include <iostream>
template <typename T>
void Swap(T& a, T& b);

int main()
{
    using namespace std;
    int i = 10;
    int j = 20;
    cout << "i = " << i << ", j = " << j << endl;
    cout << "Using compiler-enerated int swapper: \n";
    Swap(i, j);
    cout << "Now, i = " << i << ", j = " << j << endl;

    double x = 10.5;
    double y = 20.5;
    cout << "x = " << x << ", y = " << y << endl;
    cout << "Using compiler-enerated double swapper: \n";
    Swap(x, y);
    cout << "Now, x = " << x << ", y = " << y << endl;

    return 0;
}

template <typename T>
void Swap(T& a, T& b)
{
    T temp;
    temp = a;
    a = b;
    b = temp;
}
