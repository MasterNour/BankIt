#ifndef TRANSACTION_H
#define TRANSACTION_H
#include <iostream>
#include "Enums.h"
#include "Date.h"
using namespace std;

class Account;

class Transaction
{
private:
    int transactionId;
    TransactionType type;
    double amount;
    Account* account;
    Account* targetAccount;
    Date date;
    TransactionStatus status;
    static int totalTransactions;

public:
    Transaction();
    Transaction(int id, TransactionType t, double amt, Account* acc, Account* target, Date d);
    ~Transaction();

    double calculateFee() const;
    double calculateTotalAmount() const;
    void reverse();

    bool operator==(const Transaction& other) const;
    bool operator>(const Transaction& other) const;
    friend ostream& operator<<(ostream& out, const Transaction& t);

    static int getTotalTransactions();
    int getTransactionId() const;
    TransactionType getType() const;
    double getAmount() const;
    Account* getAccount() const;
    Account* getTargetAccount() const;
    Date getDate() const;
    TransactionStatus getStatus() const;
    void setTransactionId(int id);
    void setType(TransactionType t);
    void setAmount(double amt);
    void setAccount(Account* acc);
    void setTargetAccount(Account* target);
    void setDate(Date d);
    void setStatus(TransactionStatus s);
};

#endif
