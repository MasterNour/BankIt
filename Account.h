/*
    Team members:
    1- Ahmed Mohamed Mahmoud Abdelkader - 78250344
    2- Nour Eldin Mahmoud - 78250276
    3- Mostafa Mohammed Eid Khalil - 78250265
    4- Youssef Amr Attia - 78250300
*/
#ifndef ACCOUNT_H
#define ACCOUNT_H
#include <iostream>
using namespace std;

class Customer;
class AccountPlan;
class Transaction;

// a bank account, it owns the array of its transactions but not the transactions themselves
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
