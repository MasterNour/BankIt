#include <iostream>
#include "PremiumCustomer.h"
using namespace std;

PremiumCustomer::PremiumCustomer() : Customer()
{
    overdraftLimit = 5000;
    rewardPoints = 0;
}

PremiumCustomer::PremiumCustomer(const Customer& c, double limit)
    : Customer(c.getPersonId(), c.getName(), c.getCity(), c.getOccupation())
{
    setAccountsOpened(c.getAccountsOpened());
    overdraftLimit = limit;
    rewardPoints = 0;
}

void PremiumCustomer::displayInfo() const
{
    Customer::displayInfo();
    cout << "    Overdraft limit: " << overdraftLimit << " EGP | Reward points: " << rewardPoints << endl;
}

string PremiumCustomer::getRole() const
{
    return "Premium";
}

double PremiumCustomer::getOverdraftLimit() const
{
    return overdraftLimit;
}

void PremiumCustomer::addRewardPoint()
{
    rewardPoints++;
}

int PremiumCustomer::getRewardPoints() const { return rewardPoints; }
void PremiumCustomer::setOverdraftLimit(double limit) { overdraftLimit = limit; }
void PremiumCustomer::setRewardPoints(int points) { rewardPoints = points; }
