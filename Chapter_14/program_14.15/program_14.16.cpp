// stkopter1.cpp -- testing stack of pointers
#include <iostream>
#include <cstdlib>
#include <ctime>
#include "program_14.15.h"
const int Num = 10;

int main()
{
    std::srand(std::time(0)); //randomize rand()
    std::cout << "Please enter stack size: ";
    int stacksize;
    std::cin >> stacksize;
    // create an empty stack of pointers
    Stack<const char*> st(stacksize);

    // in basket
    const char* in[Num] = {
        " 1: Hank Gilgamesh",
        " 2: Kiki Ishtar",
        " 3: Betty Boop",
        " 4: Joe Camel",
        " 5: Puddy Tat",
        " 6: Bullwinkle J. Moose",
        " 7: Fearless Fred Fearless",
        " 8: Popeye the Sailor",
        " 9: Betty Rubble",
        "10: Bugs Bunny"
    };
    // out basket
    const char* out[Num];

    int processed = 0;
    int nextin = 0;
    while (processed < Num)
    {
        if (st.isempty())
            st.push(in[nextin++]);
        else if (st.isfull())
            st.pop(out[processed++]);
        else if (std::rand() % 2 && nextin < Num)
            st.push(in[nextin++]);
        else
            st.pop(out[processed++]);
    }
    std::cout << "The items in processed order are:\n";
    for (int i = 0; i < Num; i++)
        std::cout << out[i] << std::endl;
    std::cout << "Bye\n";
    return 0;
}