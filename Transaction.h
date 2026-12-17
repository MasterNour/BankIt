#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <iostream>
#include "Date.h"
#include "Enums.h"
using namespace std;

class Account;

class Transaction {
private:
    static int totalTransactions;

    int transactionId;
    TransactionType type;
    double amount;
    Account* account;
    Account* targetAccount;
    Date date;
    TransactionStatus status;

public:
    Transaction();
    Transaction(int id, TransactionType transType, double transAmount,
                Account* fromAccount, Account* toAccount, const Date& transDate);
    ~Transaction();

    int getTransactionId() const;
    TransactionType getType() const;
    double getAmount() const;
    Account* getAccount() const;
    Account* getTargetAccount() const;
    Date getDate() const;
    TransactionStatus getStatus() const;
    static int getTotalTransactions();

    void setType(TransactionType transType);
    void setAmount(double transAmount);
    void setAccount(Account* fromAccount);
    void setTargetAccount(Account* toAccount);
    void setDate(const Date& transDate);
    void setStatus(TransactionStatus transStatus);

    double calculateFee() const;
    double calculateTotalAmount() const;
    void reverse();

    bool operator==(const Transaction& other) const;
    bool operator>(const Transaction& other) const;
    friend ostream& operator<<(ostream& out, const Transaction& t);
};

#endif
