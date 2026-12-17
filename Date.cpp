#include "Date.h"
using namespace std;

Date::Date()
{
    day = 1;
    month = 1;
    year = 2026;
}

Date::Date(int d, int m, int y)
{
    day = d;
    month = m;
    year = y;
}

bool Date::isValid() const
{
    return day >= 1 && day <= 31 && month >= 1 && month <= 12 && year >= 2020 && year <= 2035;
}

bool Date::operator==(const Date& other) const
{
    return day == other.day && month == other.month && year == other.year;
}

string Date::toString() const
{
    string d = to_string(day);
    string m = to_string(month);
    if (day < 10) d = "0" + d;
    if (month < 10) m = "0" + m;
    return d + "/" + m + "/" + to_string(year);
}

int Date::getDay() const { return day; }
int Date::getMonth() const { return month; }
int Date::getYear() const { return year; }
void Date::setDay(int d) { day = d; }
void Date::setMonth(int m) { month = m; }
void Date::setYear(int y) { year = y; }
