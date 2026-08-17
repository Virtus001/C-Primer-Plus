// arith.cpp -- some C++ arithmetic
#include<iostream>

int main()
{
    using namespace std;
    float hats, heads;
    cout.setf(ios_base::fixed, ios_base::floatfield);
    cout <<"Enter a number: ";
    cin >> hats;
    cout << "Enter another number: ";
    cin >> heads;
    std::cout << "hats = " << hats << "; heads = " << heads << std::endl;
    std::cout << "hats + heads = " << hats + heads << std::endl;
    std::cout << "hats - heads = " << hats - heads << std::endl;
    std::cout << "hats * heads = " << hats * heads << std::endl;
    std::cout << "hats / heads = " << hats / heads << std::endl;
    return 0;
}