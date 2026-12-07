#include "Account.h"
#include "Customer.h"
#include <iostream>

using namespace std;

class Account {
    private:
        int accountId;
        customer *accountHolder;
        AccountType accountType;
        double balance;

        transaction *transactionHistory;
        int transactionCount;
        int transactionCapacity;
    public:
        Account(int id, customer *holder, AccountType type, double initialBalance)
            : accountId(id), accountHolder(holder), accountType(type), balance(initialBalance),
              transactionHistory(nullptr), transactionCount(0), transactionCapacity(0) {}

        ~Account() {
            delete[] transactionHistory;
        }

        void deposit(double amount) {
            if (amount > 0) {
                balance += amount;
                addTransaction("Deposit", amount);
            } else {
                cout << "Deposit amount must be positive." << endl;
            }
        }

        void withdraw(double amount) {
            if (amount > 0 && amount <= balance) {
                balance -= amount;
                addTransaction("Withdrawal", amount);
            } else {
                cout << "Insufficient funds" << endl;
            }
        }

        double getBalance() const {
            return balance;
        }

        void addTransaction(const string &type, double amount) {
            if (transactionCount >= transactionCapacity) {
                resizeTransactionHistory();
            }
            transactionHistory[transactionCount++] = {type, amount};
        }

        void resizeTransactionHistory() {
            int newCapacity = (transactionCapacity == 0) ? 1 : transactionCapacity * 2;
            transaction *newHistory = new transaction[newCapacity];
            for (int i = 0; i < transactionCount; ++i) {
                newHistory[i] = transactionHistory[i];
            }
            delete[] transactionHistory;
            transactionHistory = newHistory;
            transactionCapacity = newCapacity;
        }    
};
