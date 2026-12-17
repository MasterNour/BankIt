#include "PremiumCustomer.h"
#include <iostream>

PremiumCustomer::PremiumCustomer() : Customer(), overdraftLimit(5000), rewardPoints(0) {
}

PremiumCustomer::PremiumCustomer(int id, const std::string& personName, const std::string& personCity,
                                 Occupation occ, double limit)
    : Customer(id, personName, personCity, occ), overdraftLimit(limit), rewardPoints(0) {
}

PremiumCustomer::PremiumCustomer(const Customer& c, double limit)
    : Customer(c), overdraftLimit(limit), rewardPoints(0) {
}

void PremiumCustomer::displayInfo() const {
    std::cout << personId << " | " << name << " | " << city << " | " << getRole()
              << " | " << occupationToString(getOccupation())
              << " | accounts: " << getAccountsOpened()
              << " | overdraft limit: " << overdraftLimit << " EGP"
              << " | reward points: " << rewardPoints << std::endl;
}

std::string PremiumCustomer::getRole() const {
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
