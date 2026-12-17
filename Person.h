#ifndef PERSON_H
#define PERSON_H

#include <string>
using namespace std;

class Person {
private:
    static int totalPersons;

protected:
    int personId;
    string name;
    string city;

public:
    Person();
    Person(int id, const string& personName, const string& personCity);
    virtual ~Person();

    virtual void displayInfo() const = 0;
    virtual string getRole() const = 0;

    int getPersonId() const;
    string getName() const;
    string getCity() const;
    static int getTotalPersons();
};

#endif
