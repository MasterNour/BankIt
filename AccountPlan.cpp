#include "AccountPlan.h"
#include <iostream>

AccountPlan::AccountPlan()
    : planId(0), name(""), type(AccountType::SAVINGS), interestRate(0), transactionFee(0), minOpeningDeposit(0) {
}

AccountPlan::AccountPlan(int id, const std::string& planName, AccountType planType,
                         double rate, double fee, double minDeposit)
    : planId(id), name(planName), type(planType), interestRate(rate), transactionFee(fee), minOpeningDeposit(minDeposit) {
}

int AccountPlan::getPlanId() const { return planId; }
std::string AccountPlan::getName() const { return name; }
AccountType AccountPlan::getType() const { return type; }
double AccountPlan::getInterestRate() const { return interestRate; }
double AccountPlan::getTransactionFee() const { return transactionFee; }
double AccountPlan::getMinOpeningDeposit() const { return minOpeningDeposit; }

void AccountPlan::setName(const std::string& planName) { name = planName; }
void AccountPlan::setType(AccountType planType) { type = planType; }
void AccountPlan::setInterestRate(double rate) { interestRate = rate; }
void AccountPlan::setTransactionFee(double fee) { transactionFee = fee; }
void AccountPlan::setMinOpeningDeposit(double minDeposit) { minOpeningDeposit = minDeposit; }

void AccountPlan::displayPlan() const {
    std::cout << planId << " | " << name << " | " << accountTypeToString(type)
              << " | " << interestRate << "% interest | " << transactionFee
              << " EGP fee | min " << minOpeningDeposit << " EGP" << std::endl;
}
