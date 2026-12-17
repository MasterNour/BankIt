#ifndef PREMIUMCUSTOMER_H
#define PREMIUMCUSTOMER_H
#include "Customer.h"
using namespace std;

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
