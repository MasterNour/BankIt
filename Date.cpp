#include "Date.h"
#include <sstream>
using namespace std;

Date::Date() : day(1), month(1), year(2026) {
}

Date::Date(int d, int m, int y) : day(d), month(m), year(y) {
}

int Date::getDay() const { return day; }
int Date::getMonth() const { return month; }
int Date::getYear() const { return year; }
void Date::setDay(int d) { day = d; }
void Date::setMonth(int m) { month = m; }
void Date::setYear(int y) { year = y; }

bool Date::isValid() const {
    return day >= 1 && day <= 31 && month >= 1 && month <= 12 && year >= 2020 && year <= 2035;
}

bool Date::operator==(const Date& other) const {
    return day == other.day && month == other.month && year == other.year;
}

string Date::toString() const {
    ostringstream out;
    if (day < 10) out << "0";
    out << day << "/";
    if (month < 10) out << "0";
    out << month << "/" << year;
    return out.str();
}
