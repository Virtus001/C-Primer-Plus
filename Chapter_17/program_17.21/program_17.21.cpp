// strout.cpp --  incore formatting (output)
#include <iostream>
#include <sstream>
#include <string>

int main()
{
    using namespace std;
    ostringstream outstr;
    string hdisk;
    cout << "What's the name of your hard disk? ";
    getline(cin, hdisk);
    int cap;
    cout << "What's the capacity in GB? ";
    cin >> cap;
    // write formatted information tp string stream
    outstr << "The hard disk " << hdisk << " has a capacity of " << cap << " gigabytes.\n";
    string result = outstr.str(); // get string
    cout << result;

    return 0;
}