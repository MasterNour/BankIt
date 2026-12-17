#ifndef PERSON_H
#define PERSON_H

#include <string>

class Person {
private:
    static int totalPersons;

protected:
    int personId;
    std::string name;
    std::string city;

public:
    Person();
    Person(int id, const std::string& personName, const std::string& personCity);
    virtual ~Person();

    virtual void displayInfo() const = 0;
    virtual std::string getRole() const = 0;

    int getPersonId() const;
    std::string getName() const;
    std::string getCity() const;
    static int getTotalPersons();
};

#endif
