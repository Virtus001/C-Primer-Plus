// support.cpp -- use external variable
// compile with external.cpp
#include <iostream>
extern double warming;
void update(double dt);
void local();

using std::cout;
void update(double dt)
{
    extern double warming;
    warming += dt;
    cout << "Updating lobal warming to " << warming << " degrees.\n";
}

void local()
{
    double warming = 0.98;
    cout << "Local warming = " << warming << " degrees.\n";
    cout << "But global warming = " << ::warming << " degrees.\n";
}
