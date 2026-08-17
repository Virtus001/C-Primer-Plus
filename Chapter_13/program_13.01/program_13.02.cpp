// tabtenn0.cpp -- simple base-class methods
#include "program_13.01.h"
#include <iostream>

TableTennisPlayer::TableTennisPlayer(
    const string &fn, const string &ln, bool ht)
    : firstname(fn), lastname(ln), hasTable(ht)
{
}

void TableTennisPlayer::Name() const
{
    std::cout << lastname << ", " << firstname;
}
