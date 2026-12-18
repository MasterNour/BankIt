/*
    Team members:
    1- Ahmed Mohamed Mahmoud Abdelkader - 78250344
    2- Nour Eldin Mahmoud - 78250276
    3- Mostafa Mohammed Eid Khalil - 78250265
    4- Youssef Amr Attia - 78250300
*/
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

// every constructor adds one to the person counter
Person::Person(int id, string n, string c)
{
    personId = id;
    name = n;
    city = c;
    totalPersons++;
}

// and the destructor takes it back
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
