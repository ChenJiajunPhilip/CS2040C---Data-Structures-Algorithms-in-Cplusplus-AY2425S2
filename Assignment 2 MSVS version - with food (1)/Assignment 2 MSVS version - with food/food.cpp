#include "food.h"
#include <iostream>
using namespace std;

Food Food:: operator+(const Food& rhs) const
{
    // modify this function
    Food res = Food("",0);
    res.m_name = m_name + " " + rhs.m_name;
    res.m_calories = m_calories + rhs.m_calories;
    return res;
    //return Food("", 0);
}


bool Food:: operator<(const Food& rhs) const
{
    return true;
}

bool Food:: operator==(const Food& rhs) const
{
    return true;
}
