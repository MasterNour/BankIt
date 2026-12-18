/*
    Team members:
    1- Ahmed Mohamed Mahmoud Abdelkader - 78250344
    2- Nour Eldin Mahmoud - 78250276
    3- Mostafa Mohammed Eid Khalil - 78250265
    4- Youssef Amr Attia - 78250300
*/
#include "Transaction.h"
#include "Account.h"
#include "AccountPlan.h"
using namespace std;

int Transaction::totalTransactions = 0;

Transaction::Transaction()
{
    transactionId = 0;
    type = TransactionType::DEPOSIT;
    amount = 0;
    account = nullptr;
    targetAccount = nullptr;
    status = TransactionStatus::COMPLETED;
    totalTransactions++;
}

// every constructor adds one to the transaction counter
Transaction::Transaction(int id, TransactionType t, double amt, Account* acc, Account* target, Date d)
{
    transactionId = id;
    type = t;
    amount = amt;
    account = acc;
    targetAccount = target;
    date = d;
    status = TransactionStatus::COMPLETED;
    totalTransactions++;
}

// and the destructor takes it back
Transaction::~Transaction()
{
    totalTransactions--;
}

// deposits are free, the other types pay the fee of the account plan
double Transaction::calculateFee() const
{
    if (type == TransactionType::DEPOSIT) return 0;
    if (account == nullptr || account->getPlan() == nullptr) return 0;
    return account->getPlan()->getTransactionFee();
}

// amount plus fee
double Transaction::calculateTotalAmount() const
{
    return amount + calculateFee();
}

// marks the transaction as reversed, the money is moved by BankSystem
void Transaction::reverse()
{
    status = TransactionStatus::REVERSED;
}

// same type, accounts, amount and date
bool Transaction::operator==(const Transaction& other) const
{
    return type == other.type && account == other.account && targetAccount == other.targetAccount
        && amount == other.amount && date == other.date;
}

// compares the total amounts
bool Transaction::operator>(const Transaction& other) const
{
    return calculateTotalAmount() > other.calculateTotalAmount();
}

// prints the transaction on one line
ostream& operator<<(ostream& out, const Transaction& t)
{
    out << "Transaction " << t.transactionId << " | " << transactionTypeToString(t.type);
    if (t.account != nullptr) out << " | Account " << t.account->getAccountId();
    if (t.targetAccount != nullptr) out << " -> Account " << t.targetAccount->getAccountId();
    out << " | Amount: " << t.amount << " | Fee: " << t.calculateFee()
        << " | Date: " << t.date.toString() << " | " << transactionStatusToString(t.status);
    return out;
}

int Transaction::getTotalTransactions() { return totalTransactions; }
int Transaction::getTransactionId() const { return transactionId; }
TransactionType Transaction::getType() const { return type; }
double Transaction::getAmount() const { return amount; }
Account* Transaction::getAccount() const { return account; }
Account* Transaction::getTargetAccount() const { return targetAccount; }
Date Transaction::getDate() const { return date; }
TransactionStatus Transaction::getStatus() const { return status; }
void Transaction::setTransactionId(int id) { transactionId = id; }
void Transaction::setType(TransactionType t) { type = t; }
void Transaction::setAmount(double amt) { amount = amt; }
void Transaction::setAccount(Account* acc) { account = acc; }
void Transaction::setTargetAccount(Account* target) { targetAccount = target; }
void Transaction::setDate(Date d) { date = d; }
void Transaction::setStatus(TransactionStatus s) { status = s; }
