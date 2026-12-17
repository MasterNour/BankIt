#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "Person.h"
#include "Enums.h"
using namespace std;

class Customer : public Person {
private:
    Occupation occupation;
    int accountsOpened;

public:
    Customer();
    Customer(int id, const string& personName, const string& personCity, Occupation occ);

    void displayInfo() const override;
    string getRole() const override;

    bool canOpenAccount() const;
    void addAccount();
    virtual double getOverdraftLimit() const;
    virtual void addRewardPoint();

    Occupation getOccupation() const;
    int getAccountsOpened() const;
    void setOccupation(Occupation occ);
};

#endif
