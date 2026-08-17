// variadic2.cpp
#include <iostream>
#include <string>

void show_list() {}

// definition for 1 parameters
template<typename T>
void show_list(const T& value)
{
    std::cout << value << '\n';
}

// definition for 1 or more parameters
template<typename T, typename... Args>
void show_list(const T& value, const Args&... args)
{
    std::cout << value << ", ";
    show_list(args...);
}

int main()
{
    int n = 14;
    double x = 2.71828;
    std::string mr = "Mr, String objects!";
    show_list(n, x);
    show_list(x*x, '!', 7, mr);
    return 0;
}
