// nested.cpp -- using a queue with a nested class
#include <iostream>
#include "program_15.05.h"
#include <string>

int main()
{
    using std::cout;
    using std::cin;
    using std::endl;
    using std::string;

    QueueTP<string> cs(5);
    string temp;

    while (!cs.isfull())
    {
        cout << "Please enter your name. You will be "
            << "served in the order of arrival.\nname: ";
        getline(cin, temp);
        cs.enqueue(temp);
    }
    cout << "The queue is full. Processing begins!\n";
    while (!cs.isempty())
    {
        cs.dequeue(temp);
        cout << "Now processing " << temp << "...\n";
    }
    return 0;
}