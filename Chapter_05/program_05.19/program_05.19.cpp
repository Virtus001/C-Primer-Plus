// textin4.cpp -- reading chars to cin.get()
#include<iostream>
int main()
{
    using namespace std;
    char ch;
    int count = 0;
    
    while((ch = cin.get()) != EOF)
    {
        cout.put(ch);
        ++count;
    }
    cout << endl << count << " characters  read\n";
    return 0;
}