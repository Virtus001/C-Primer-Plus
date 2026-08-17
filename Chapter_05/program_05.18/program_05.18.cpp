// textin3.cpp -- reading chars to end file
#include<iostream>
int main()
{
    using namespace std;
    char ch;
    int count = 0;
    cin.get(ch); // can read blank space
    while(cin.fail() == false)
    {
        cout << ch;
        ++count;
        cin.get(ch);
    }
    cout << endl << count << " characters  read\n";
    return 0;
}