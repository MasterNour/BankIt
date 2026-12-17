#include <iostream>
#include "AccountPlan.h"
using namespace std;

AccountPlan::AccountPlan()
{
    planId = 0;
    name = "";
    type = AccountType::SAVINGS;
    interestRate = 0;
    transactionFee = 0;
    minOpeningDeposit = 0;
}

AccountPlan::AccountPlan(int id, string n, AccountType t, double rate, double fee, double minDeposit)
{
    planId = id;
    name = n;
    type = t;
    interestRate = rate;
    transactionFee = fee;
    minOpeningDeposit = minDeposit;
}

void AccountPlan::displayPlan() const
{
    cout << planId << " | " << name << " | " << accountTypeToString(type) << " | "
         << interestRate << "% interest | " << transactionFee << " EGP fee | min "
         << minOpeningDeposit << " EGP" << endl;
}

int AccountPlan::getPlanId() const { return planId; }
string AccountPlan::getName() const { return name; }
AccountType AccountPlan::getType() const { return type; }
double AccountPlan::getInterestRate() const { return interestRate; }
double AccountPlan::getTransactionFee() const { return transactionFee; }
double AccountPlan::getMinOpeningDeposit() const { return minOpeningDeposit; }
void AccountPlan::setPlanId(int id) { planId = id; }
void AccountPlan::setName(string n) { name = n; }
void AccountPlan::setType(AccountType t) { type = t; }
void AccountPlan::setInterestRate(double rate) { interestRate = rate; }
void AccountPlan::setTransactionFee(double fee) { transactionFee = fee; }
void AccountPlan::setMinOpeningDeposit(double minDeposit) { minOpeningDeposit = minDeposit; }
