/*
    Team members:
    1- Ahmed Mohamed Mahmoud Abdelkader - 78250344
    2- Nour Eldin Mahmoud - 78250276
    3- Mostafa Mohammed Eid Khalil - 78250265
    4- Youssef Amr Attia - 78250300
*/
#ifndef ACCOUNTPLAN_H
#define ACCOUNTPLAN_H
#include <string>
#include "Enums.h"
using namespace std;

// an account plan from the bank catalogue (name, interest, fee, minimum deposit)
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
