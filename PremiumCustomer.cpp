#include "PremiumCustomer.h"
#include <iostream>
using namespace std;

PremiumCustomer::PremiumCustomer() : Customer(), overdraftLimit(5000), rewardPoints(0) {
}

PremiumCustomer::PremiumCustomer(int id, const string& personName, const string& personCity,
                                 Occupation occ, double limit)
    : Customer(id, personName, personCity, occ), overdraftLimit(limit), rewardPoints(0) {
}

PremiumCustomer::PremiumCustomer(const Customer& c, double limit)
    : Customer(c), overdraftLimit(limit), rewardPoints(0) {
}

void PremiumCustomer::displayInfo() const {
    cout << personId << " | " << name << " | " << city << " | " << getRole()
              << " | " << occupationToString(getOccupation())
              << " | accounts: " << getAccountsOpened()
              << " | overdraft limit: " << overdraftLimit << " EGP"
              << " | reward points: " << rewardPoints << endl;
}

string PremiumCustomer::getRole() const {
    return "Premium";
}

double PremiumCustomer::getOverdraftLimit() const {
    return overdraftLimit;
}

void PremiumCustomer::addRewardPoint() {
    rewardPoints++;
}

int PremiumCustomer::getRewardPoints() const { return rewardPoints; }
void PremiumCustomer::setOverdraftLimit(double limit) { overdraftLimit = limit; }
