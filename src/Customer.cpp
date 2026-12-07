#include "Customer.h"
#include <iostream>
using namespace std;
 class customer : public Person {
    private:
        int customerId;
        string name;
        string email;
        string phoneNumber;

    public:
        customer(int id, const string &name, const string &email, const string &phone)
            : Person(id, name, email), customerId(id), name(name), email(email), phoneNumber(phone) {}


        int getCustomerId() const {
            return customerId;
        }

        string getName() const {
            return name;
        }

        string getEmail() const {
            return email;
        }

        string getPhoneNumber() const {
            return phoneNumber;
        }








 }