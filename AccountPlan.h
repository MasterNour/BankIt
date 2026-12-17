#ifndef ACCOUNTPLAN_H
#define ACCOUNTPLAN_H

#include <string>
#include "Enums.h"

class AccountPlan {
private:
    int planId;
    std::string name;
    AccountType type;
    double interestRate;
    double transactionFee;
    double minOpeningDeposit;

public:
    AccountPlan();
    AccountPlan(int id, const std::string& planName, AccountType planType,
                double rate, double fee, double minDeposit);

    int getPlanId() const;
    std::string getName() const;
    AccountType getType() const;
    double getInterestRate() const;
    double getTransactionFee() const;
    double getMinOpeningDeposit() const;

    void setName(const std::string& planName);
    void setType(AccountType planType);
    void setInterestRate(double rate);
    void setTransactionFee(double fee);
    void setMinOpeningDeposit(double minDeposit);

    void displayPlan() const;
};

#endif
