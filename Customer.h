/*
    Team members:
    1- Ahmed Mohamed Mahmoud Abdelkader - 78250344
    2- Nour Eldin Mahmoud - 78250276
    3- Mostafa Mohammed Eid Khalil - 78250265
    4- Youssef Amr Attia - 78250300
*/
#ifndef CUSTOMER_H
#define CUSTOMER_H
#include "Person.h"
#include "Enums.h"
#include <string>
using namespace std;

// a normal customer, the middle class of the chain
class Customer : public Person
{
private:
    Occupation occupation;
    int accountsOpened;

public:
    Customer();
    Customer(int id, string n, string c, Occupation o , int a = 0 );

    virtual void displayInfo() const override ;
    virtual string getRole() const override ;
    bool canOpenAccount() const;
    void addAccount();
    virtual double getOverdraftLimit() const;
    virtual void addRewardPoint();

    Occupation getOccupation() const;
    int getAccountsOpened() const;
    void setOccupation(Occupation o);
    void setAccountsOpened(int a);
};

#endif
