// newexcp.ccpp -- the bad_alloc exception
# include <iostream>
# include <new> // for bad_alloc class
#include <cstdlib> // for exit()
using namespace std;

struct Big
{
    double stuff[10000];
};

int main()
{
    Big *pb;
    try
    {
        cout << "Trying to get a big block of memory:\n";
        pb = new Big[10000];
        cout << "Got past the new request:\n";
    }
    catch (bad_alloc & ba)
    {
        cout << "Caught the exception!\n";
        cout << ba.what() << endl;
        exit(EXIT_FAILURE);
    }
    cout << "Memory successfully allocated.\n";
    pb[0].stuff[0] = 4.0; // use the memory
    cout << pb[0].stuff[0] << endl;
    delete [] pb; // don't forget to free the allocated memory
    return 0;
}