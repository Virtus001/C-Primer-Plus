// ourfunc.cpp
#include<iostream>

void simon(int n);

int main()
{
    using namespace std;
    simon(3);
    cout << "Pick an integer: ";
    int count;
    cin >> count;
    simon(count);
    cout << "Done!" << endl;
    return 0;
}

void simon(int n)
{
    std::cout << "Simon says touch your toes " << n << " times." << std::endl;
}