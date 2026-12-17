#ifndef ACCOUNTPLAN_H
#define ACCOUNTPLAN_H

#include <string>
#include "Enums.h"
using namespace std;

class AccountPlan {
private:
    int planId;
    string name;
    AccountType type;
    double interestRate;
    double transactionFee;
    double minOpeningDeposit;

public:
    AccountPlan();
    AccountPlan(int id, const string& planName, AccountType planType,
                double rate, double fee, double minDeposit);

    int getPlanId() const;
    string getName() const;
    AccountType getType() const;
    double getInterestRate() const;
    double getTransactionFee() const;
    double getMinOpeningDeposit() const;

    void setName(const string& planName);
    void setType(AccountType planType);
    void setInterestRate(double rate);
    void setTransactionFee(double fee);
    void setMinOpeningDeposit(double minDeposit);

    void displayPlan() const;
};

#endif
