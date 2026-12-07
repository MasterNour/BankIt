#ifndef PERSON_H
#define PERSON_H

#include <iostream>
#include <string>
using namespace std;

class Person {
private:

int personId;
string firstName;
string lastName;
string dateOfBirth;
string nationalId;
string phoneNumber;
string email;
string address;

public:

Person();
Person(int id, string first, string last);

void setFirstName(string first);
void setLastName(string last);
void setPhoneNumber(string phone);
void setEmail(string email);
void setAddress(string address);


int getPersonId() const;
string getFullName() const;
string getPhoneNumber() const;
string getEmail() const;

void displayInfo() const;


~Person();
};

#endif