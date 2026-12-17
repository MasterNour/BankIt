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

Transaction::~Transaction()
{
    totalTransactions--;
}

double Transaction::calculateFee() const
{
    if (type == TransactionType::DEPOSIT) return 0;
    if (account == nullptr || account->getPlan() == nullptr) return 0;
    return account->getPlan()->getTransactionFee();
}

double Transaction::calculateTotalAmount() const
{
    return amount + calculateFee();
}

void Transaction::reverse()
{
    status = TransactionStatus::REVERSED;
}

bool Transaction::operator==(const Transaction& other) const
{
    return type == other.type && account == other.account && targetAccount == other.targetAccount
        && amount == other.amount && date == other.date;
}

bool Transaction::operator>(const Transaction& other) const
{
    return calculateTotalAmount() > other.calculateTotalAmount();
}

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
