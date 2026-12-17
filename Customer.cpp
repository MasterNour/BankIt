#include "Customer.h"
#include <iostream>

Customer::Customer() : Person(), occupation(Occupation::STUDENT), accountsOpened(0) {
}

Customer::Customer(int id, const std::string& personName, const std::string& personCity, Occupation occ)
    : Person(id, personName, personCity), occupation(occ), accountsOpened(0) {
}

void Customer::displayInfo() const {
    std::cout << personId << " | " << name << " | " << city << " | " << getRole()
              << " | " << occupationToString(occupation)
              << " | accounts: " << accountsOpened << std::endl;
}

std::string Customer::getRole() const {
    return "Customer";
}

bool Customer::canOpenAccount() const {
    return accountsOpened < 3;
}

void Customer::addAccount() {
    accountsOpened++;
}

double Customer::getOverdraftLimit() const {
    return 0;
}

void Customer::addRewardPoint() {
}

Occupation Customer::getOccupation() const { return occupation; }
int Customer::getAccountsOpened() const { return accountsOpened; }
void Customer::setOccupation(Occupation occ) { occupation = occ; }
