// twotemps.cpp -- using overloaded template functions
#include <iostream>

template <typename T>
void Swap(T& a, T& b);

template <typename T>
void Swap(T* a, T* b, int n);

void Show(int a[]);
const int Lim = 8;

int main()
{
    using namespace std;
    int i = 10, j = 20;
    cout << "i, j = " << i << ", " << j << '\n';
    cout << "Using compiler-generated int swapper:\n";
    Swap(i, j);
    cout << "i, j = " << i << ", " << j << '\n';

    int d1[Lim] = {0, 1, 2, 3, 4};
    int d2[Lim] = {5, 6, 7, 8, 9};
    cout << "Original arrays:\n";
    Show(d1);
    Show(d2);
    Swap(d1, d2, Lim);
    cout << "Swapped arrays:\n";
    Show(d1);
    Show(d2);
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

template <typename T>
void Swap(T* a, T* b, int n)
{
    T temp;
    for (int i = 0; i < n; i++)
    {
        temp = a[i];
        a[i] = b[i];
        b[i] = temp;
    }
}

void Show(int a[])
{
    for (int i = 0; i < Lim; i++)
    {
        std::cout << a[i] << " "; 
    }
    std::cout << std::endl;
}
