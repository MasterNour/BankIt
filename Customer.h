#ifndef CUSTOMER_H
#define CUSTOMER_H

#include "Person.h"
#include "Enums.h"

class Customer : public Person {
private:
    Occupation occupation;
    int accountsOpened;

public:
    Customer();
    Customer(int id, const std::string& personName, const std::string& personCity, Occupation occ);

    void displayInfo() const override;
    std::string getRole() const override;

    bool canOpenAccount() const;
    void addAccount();
    virtual double getOverdraftLimit() const;
    virtual void addRewardPoint();

    Occupation getOccupation() const;
    int getAccountsOpened() const;
    void setOccupation(Occupation occ);
};

#endif
