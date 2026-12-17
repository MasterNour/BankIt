#include "Transaction.h"
#include "Account.h"
#include "AccountPlan.h"
using namespace std;

int Transaction::totalTransactions = 0;

Transaction::Transaction()
    : transactionId(0), type(TransactionType::DEPOSIT), amount(0), account(nullptr),
      targetAccount(nullptr), date(), status(TransactionStatus::COMPLETED) {
    totalTransactions++;
}

Transaction::Transaction(int id, TransactionType transType, double transAmount,
                         Account* fromAccount, Account* toAccount, const Date& transDate)
    : transactionId(id), type(transType), amount(transAmount), account(fromAccount),
      targetAccount(toAccount), date(transDate), status(TransactionStatus::COMPLETED) {
    totalTransactions++;
}

Transaction::~Transaction() {
    totalTransactions--;
}

int Transaction::getTransactionId() const { return transactionId; }
TransactionType Transaction::getType() const { return type; }
double Transaction::getAmount() const { return amount; }
Account* Transaction::getAccount() const { return account; }
Account* Transaction::getTargetAccount() const { return targetAccount; }
Date Transaction::getDate() const { return date; }
TransactionStatus Transaction::getStatus() const { return status; }
int Transaction::getTotalTransactions() { return totalTransactions; }

void Transaction::setType(TransactionType transType) { type = transType; }
void Transaction::setAmount(double transAmount) { amount = transAmount; }
void Transaction::setAccount(Account* fromAccount) { account = fromAccount; }
void Transaction::setTargetAccount(Account* toAccount) { targetAccount = toAccount; }
void Transaction::setDate(const Date& transDate) { date = transDate; }
void Transaction::setStatus(TransactionStatus transStatus) { status = transStatus; }

double Transaction::calculateFee() const {
    if (type == TransactionType::DEPOSIT || account == nullptr || account->getPlan() == nullptr) {
        return 0;
    }
    return account->getPlan()->getTransactionFee();
}

double Transaction::calculateTotalAmount() const {
    return amount + calculateFee();
}

void Transaction::reverse() {
    status = TransactionStatus::REVERSED;
}

bool Transaction::operator==(const Transaction& other) const {
    return type == other.type && account == other.account &&
           targetAccount == other.targetAccount && amount == other.amount &&
           date == other.date;
}

bool Transaction::operator>(const Transaction& other) const {
    return calculateTotalAmount() > other.calculateTotalAmount();
}

ostream& operator<<(ostream& out, const Transaction& t) {
    out << "Transaction " << t.transactionId << " | " << transactionTypeToString(t.type)
        << " | account ";
    if (t.account != nullptr) {
        out << t.account->getAccountId();
    } else {
        out << 0;
    }
    if (t.targetAccount != nullptr) {
        out << " -> account " << t.targetAccount->getAccountId();
    }
    out << " | amount " << t.amount << " EGP | fee " << t.calculateFee()
        << " EGP | " << t.date.toString() << " | " << transactionStatusToString(t.status);
    return out;
}
