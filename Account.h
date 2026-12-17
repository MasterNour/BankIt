#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <iostream>
using namespace std;

class Customer;
class AccountPlan;
class Transaction;

class Account {
private:
    int accountId;
    Customer* owner;
    AccountPlan* plan;
    double balance;
    Transaction** history;
    int historyCount;
    int historyCapacity;

public:
    Account();
    Account(int id, Customer* accountOwner, AccountPlan* accountPlan, double openingDeposit);
    Account(const Account& other);
    Account& operator=(const Account& other);
    ~Account();

    int getAccountId() const;
    Customer* getOwner() const;
    AccountPlan* getPlan() const;
    double getBalance() const;
    int getHistoryCount() const;
    int getHistoryCapacity() const;
    void setOwner(Customer* accountOwner);
    void setPlan(AccountPlan* accountPlan);

    bool addTransaction(Transaction* t);
    double getAvailableBalance() const;
    bool canWithdraw(double totalAmount) const;
    Account& operator+=(double amount);
    Account& operator-=(double amount);
    double calculateYearlyInterest() const;
    void printStatement() const;
    bool isOwnedBy(const Customer* customer) const;

    friend ostream& operator<<(ostream& out, const Account& a);
};

#endif
