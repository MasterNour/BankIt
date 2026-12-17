#include "Person.h"
using namespace std;

int Person::totalPersons = 0;

Person::Person() : personId(0), name(""), city("") {
    totalPersons++;
}

Person::Person(int id, const string& personName, const string& personCity)
    : personId(id), name(personName), city(personCity) {
    totalPersons++;
}

Person::~Person() {
}

int Person::getPersonId() const { return personId; }
string Person::getName() const { return name; }
string Person::getCity() const { return city; }
int Person::getTotalPersons() { return totalPersons; }
