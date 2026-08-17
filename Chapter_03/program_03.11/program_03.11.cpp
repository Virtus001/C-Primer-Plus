// divide.cpp -- integer and floating-point divsion
#include <iostream>
int main()
{
    using namespace std;
    cout.setf(ios_base::fixed, ios_base::floatfield);
    cout << "Integer division: 9/5 = " << 9/5 << endl;
    cout << "Floating-point divsion: 9.0/5.0 = " << 9.0 / 5.0 << endl;
    cout << "Mixed divsion: 9.0/5 = " << 9.0/5 << endl;
    cout << "double constants: 1.e7f/9.0f = " << 1.e7f/9.0f << endl; 
    return 0;
}