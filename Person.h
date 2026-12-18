/*
    Team members:
    1- Ahmed Mohamed Mahmoud Abdelkader - 78250344
    2- Nour Eldin Mahmoud - 78250276
    3- Mostafa Mohammed Eid Khalil - 78250265
    4- Youssef Amr Attia - 78250300
*/
#ifndef PERSON_H
#define PERSON_H
#include <string>
using namespace std;

// abstract base class for every person the bank knows about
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
