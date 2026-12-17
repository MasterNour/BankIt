#include "Person.h"
using namespace std;

int Person::totalPersons = 0;

Person::Person()
{
    personId = 0;
    name = "";
    city = "";
    totalPersons++;
}

Person::Person(int id, string n, string c)
{
    personId = id;
    name = n;
    city = c;
    totalPersons++;
}

Person::~Person()
{
    totalPersons--;
}

int Person::getPersonId() const { return personId; }
string Person::getName() const { return name; }
string Person::getCity() const { return city; }
void Person::setPersonId(int id) { personId = id; }
void Person::setName(string n) { name = n; }
void Person::setCity(string c) { city = c; }
int Person::getTotalPersons() { return totalPersons; }
