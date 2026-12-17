#ifndef ACCOUNT_H
#define ACCOUNT_H
#include <iostream>
using namespace std;

class Customer;
class AccountPlan;
class Transaction;

class Account
{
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
    Account(int id, Customer* o, AccountPlan* p, double openingDeposit);
    Account(const Account& other);
    Account& operator=(const Account& other);
    ~Account();

    bool addTransaction(Transaction* t);
    double getAvailableBalance() const;
    bool canWithdraw(double totalAmount) const;
    Account& operator+=(double amount);
    Account& operator-=(double amount);
    double calculateYearlyInterest() const;
    void printStatement() const;
    bool isOwnedBy(const Customer* c) const;
    friend ostream& operator<<(ostream& out, const Account& a);

    int getAccountId() const;
    Customer* getOwner() const;
    AccountPlan* getPlan() const;
    double getBalance() const;
    int getHistoryCount() const;
    int getHistoryCapacity() const;
    void setAccountId(int id);
    void setOwner(Customer* o);
    void setPlan(AccountPlan* p);
    void setBalance(double b);
};

#endif
