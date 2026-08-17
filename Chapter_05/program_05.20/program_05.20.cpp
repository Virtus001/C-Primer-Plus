// nested.cpp -- nested loops and 2-D array
#include <iostream>
const int Cities =5;
const int Years = 4;
int main()
{
    using namespace std;
    const char * cities[Cities] = {
        "aaaa",
        "bbbb",
        "cccc",
        "dddd",
        "eeee",
    };
    int maxtemps[Years][Cities] = {
        {11,12,13,14,15},
        {21,22,23,24,25},
        {31,32,33,34,35},
        {41,42,43,44,45}
    };
    cout << "Maximum temperatures for 2008 - 2011\n\n";
    for(int city = 0; city < Cities; ++city)
    {
        cout << cities[city] << ":\t";
        for (int year = 0; year < Years; ++year)
        {
            cout << maxtemps[year][city] << "\t";
        }
        cout << endl;
    }
    return 0;
}