// aqrt.cpp
#include<iostream>
#include<cmath>

int main()
{
    using namespace std;
    double area;
    cout << "Enter the floor area, in square feet, of your home: ";
    cin >> area;
    double side = sqrt(area);
    cout << "Tat's the equivalent of a square " << side
         << " feet to the side." << endl;
    cout << "How fascinationg!" << endl;
    return 0;
}