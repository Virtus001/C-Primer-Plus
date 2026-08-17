// usenmsp.cpp -- using namespaces
#include <iostream>
#include "program_09.11.h"
void other(void);
void another(void);

int main()
{
    debts::Debt golf = {{"Benny", "Goatsniff"}, 120.0};
    debts::showDebt(golf);
    other();
    another();
    return 0;
}

void other(void)
{
    using std::cout;
    using std::endl;
    pers::Person dg = {"Doodles", "Glister"};
    pers::showPerson(dg);
    cout<< endl;
    debts::Debt zippy[3];
    int i;
    for (i = 0; i < 3; i++)
    {
        debts::getDebt(zippy[i]);
    }
    for (i = 0; i < 3; i++)
    {
        debts::showDebt(zippy[i]);
    }
    cout << "Total debt: $" << debts::sumDebt(zippy, 3) << endl;
    return;
}

void another(void)
{
    using pers::Person;
    Person collector = {"Milo", "Rightshift"};
    pers::showPerson(collector);
    std::cout << std::endl;
}
