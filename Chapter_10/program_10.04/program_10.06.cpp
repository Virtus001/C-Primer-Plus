// usestokq.cpp -- using the Stock class
// compile with stock10.cpp
#include <iostream>
#include "program_10.04.h"

int main()
{
    {
        std::cout << "Using constructors to create new objects\n";
        Stock stock1("NanoSmart", 12, 20.0);
        stock1.show();
        Stock stock2 = Stock("Boofo Objects", 2, 2.0);
        stock2.show();

        std::cout << "Assigning stock1 to stock2:\n";
        stock2 = stock1;
        std::cout << "Listing stock1 and stock2:\n";
        stock1.show();
        stock2.show();

        std::cout << "Using a constructor to reset an object\n";
        stock1 = Stock("Nifty Foods", 10, 50.0);
        std::cout << "Revised stock1:\n";
        stock1.show();
        std::cout << "Done\n";
    }
    return 0;
}
