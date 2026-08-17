// strin.cpp -- formatted reading from a char array
#include <iostream>
#include <sstream>
#include <string>

int main()
{
    using namespace std;
    string lit = "It was a dark and stormy day, and the full moon glowed brightly in the sky.";
    istringstream instr(lit); // use lit as source
    string word;
    while (instr >> word) // read a word
        cout << word << endl; // write a word
    return 0;
}