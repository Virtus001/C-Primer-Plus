// pointer.cpp -- our first pointer variable
#include <iostream>
int main()
{
    using namespace std;
    int updates = 6;
    int *p_updates;
    p_updates = &updates;

    // express value two ways
    cout << "Values: updates = " << updates << ", *p_updates = " << *p_updates << endl;
    // express address two ways
    cout << "Address: &updates = " << &updates << ", p_updates = " << p_updates << endl;
    // using pointer to change value
    *p_updates += 1;
    cout << "Now updates = " << updates << endl;
    return 0;
}