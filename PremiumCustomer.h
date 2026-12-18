/*
    Team members:
    1- Ahmed Mohamed Mahmoud Abdelkader - 78250344
    2- Nour Eldin Mahmoud - 78250276
    3- Mostafa Mohammed Eid Khalil - 78250265
    4- Youssef Amr Attia - 78250300
*/
#ifndef PREMIUMCUSTOMER_H
#define PREMIUMCUSTOMER_H
#include "Customer.h"
#include <iostream>
using namespace std;

// premium customer, has an overdraft limit and reward points
class PremiumCustomer : public Customer
{
private:
    double overdraftLimit;
    int rewardPoints;

public:
    PremiumCustomer();
    PremiumCustomer(int id, string n, string c, Occupation o , int a , double l , int r);
    PremiumCustomer(const Customer& c, double limit = 5000);

    virtual void displayInfo() const override ;
    virtual string getRole() const override ;
    virtual double getOverdraftLimit() const override ;
    virtual void addRewardPoint() override ;

    int getRewardPoints() const;
    void setOverdraftLimit(double l);
    void setRewardPoints(int r );
};

#endif
