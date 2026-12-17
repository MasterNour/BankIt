#include "Person.h"

int Person::totalPersons = 0;

Person::Person() : personId(0), name(""), city("") {
    totalPersons++;
}

Person::Person(int id, const std::string& personName, const std::string& personCity)
    : personId(id), name(personName), city(personCity) {
    totalPersons++;
}

Person::~Person() {
}

int Person::getPersonId() const { return personId; }
std::string Person::getName() const { return name; }
std::string Person::getCity() const { return city; }
int Person::getTotalPersons() { return totalPersons; }
