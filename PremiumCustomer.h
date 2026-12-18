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
using namespace std;

// premium customer, has an overdraft limit and reward points
class PremiumCustomer : public Customer
{
private:
    double overdraftLimit;
    int rewardPoints;

public:
    PremiumCustomer();
    PremiumCustomer(const Customer& c, double limit = 5000);

    virtual void displayInfo() const;
    virtual string getRole() const;
    virtual double getOverdraftLimit() const;
    virtual void addRewardPoint();

    int getRewardPoints() const;
    void setOverdraftLimit(double limit);
    void setRewardPoints(int points);
};

#endif
