#ifndef ACCOUNTPLAN_H
#define ACCOUNTPLAN_H
#include <string>
#include "Enums.h"
using namespace std;

class AccountPlan
{
private:
    int planId;
    string name;
    AccountType type;
    double interestRate;
    double transactionFee;
    double minOpeningDeposit;

public:
    AccountPlan();
    AccountPlan(int id, string n, AccountType t, double rate, double fee, double minDeposit);

    void displayPlan() const;

    int getPlanId() const;
    string getName() const;
    AccountType getType() const;
    double getInterestRate() const;
    double getTransactionFee() const;
    double getMinOpeningDeposit() const;
    void setPlanId(int id);
    void setName(string n);
    void setType(AccountType t);
    void setInterestRate(double rate);
    void setTransactionFee(double fee);
    void setMinOpeningDeposit(double minDeposit);
};

#endif
