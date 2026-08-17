// morechar.cpp -- the char type and int contrasted
#include <iostream>

int main()
{
    using namespace std;
    char ch = 'M';
    int i = ch;
    cout << "The ASCII code for " << ch << " is " << i << endl;
    cout << "Add onr to the character code: " << endl;
    ch += 1;
    i += 1;
    cout << "The ASCII code for " << ch << " is " << i << endl;
    cout << "Displaing char ch using cout.put(ch): ";
    cout.put(ch);
    cout.put('!');
    cout << endl << '$';
    cout << endl << "Done" << endl;
    return 0;
}