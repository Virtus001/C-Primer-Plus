#include<iostream>

int main()
{
    using namespace std;
    int carrots;
    cout << "How many carrots do ou have?" << endl;
    cin >> carrots;
    cout << "Here are two more." << endl;
    carrots += 2;
    cout << "Now you have " << carrots << " carrots." << endl;
    return 0;
}