#ifndef PERSON_H
#define PERSON_H
#include <string>
using namespace std;

class Person
{
protected:
    int personId;
    string name;
    string city;

private:
    static int totalPersons;

public:
    Person();
    Person(int id, string n, string c);
    virtual ~Person();

    virtual void displayInfo() const = 0;
    virtual string getRole() const = 0;

    int getPersonId() const;
    string getName() const;
    string getCity() const;
    void setPersonId(int id);
    void setName(string n);
    void setCity(string c);
    static int getTotalPersons();
};

#endif
