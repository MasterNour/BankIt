#include <iostream>
using namespace std;

class Person{
      private:
       int personId;
          string firstName;
          string lastName;
          string personEmail;
          string phoneNumber;
          string personAddress;
          string dateOfBirth;


      public:
          Person(int id, const string &first, const string &last, const string &email, const string &phone, const string &address, const string &dob)
              : personId(id), firstName(first), lastName(last), personEmail(email), phoneNumber(phone), personAddress(address), dateOfBirth(dob) {}

        void setPersonId(int id) {
              personId = id;
          }

        void setFirstName(const string &first) {
              firstName = first;
          }

        void setLastName(const string &last) {
              lastName = last;
          }

        void setPersonEmail(const string &email) {
              personEmail = email;
          }

        void setPhoneNumber(const string &phone) {
              phoneNumber = phone;
          }

        void setPersonAddress(const string &address) {
              personAddress = address;
          }

        void setDateOfBirth(const string &dob) {
              dateOfBirth = dob;
          }


          int getPersonId() const {
              return personId;
          }

          string getFirstName() const {
              return firstName;
          }

          string getLastName() const {
              return lastName;
          }

          string getPersonEmail() const {
              return personEmail;
          }

          string getPhoneNumber() const {
              return phoneNumber;
          }

          string getAddress() const {
              return address;
          }

          string getDateOfBirth() const {
              return dateOfBirth;
          }


          void displayInfo() const {
              cout << "Person ID: " << personId << endl;
              cout << "Name: " << firstName << " " << lastName << endl;
              cout << "Email: " << personEmail << endl;
              cout << "Phone Number: " << phoneNumber << endl;
              cout << "Address: " << address << endl;
              cout << "Date of Birth: " << dateOfBirth << endl;
          }
        

          Person::~Person() {}









};
     