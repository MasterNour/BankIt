#include "Account.h"
#include "Customer.h"
#include "AccountPlan.h"
#include "Transaction.h"
using namespace std;

Account::Account()
    : accountId(0), owner(nullptr), plan(nullptr), balance(0), historyCount(0), historyCapacity(2) {
    history = new Transaction*[historyCapacity];
}

Account::Account(int id, Customer* accountOwner, AccountPlan* accountPlan, double openingDeposit)
    : accountId(id), owner(accountOwner), plan(accountPlan), balance(openingDeposit),
      historyCount(0), historyCapacity(2) {
    history = new Transaction*[historyCapacity];
}

Account::Account(const Account& other)
    : accountId(other.accountId), owner(other.owner), plan(other.plan), balance(other.balance),
      historyCount(other.historyCount), historyCapacity(other.historyCapacity) {
    history = new Transaction*[historyCapacity];
    for (int i = 0; i < historyCount; i++) {
        history[i] = other.history[i];
    }
}

Account& Account::operator=(const Account& other) {
    if (this == &other) return *this;
    delete[] history;
    accountId = other.accountId;
    owner = other.owner;
    plan = other.plan;
    balance = other.balance;
    historyCount = other.historyCount;
    historyCapacity = other.historyCapacity;
    history = new Transaction*[historyCapacity];
    for (int i = 0; i < historyCount; i++) {
        history[i] = other.history[i];
    }
    return *this;
}

Account::~Account() {
    delete[] history;
}

int Account::getAccountId() const { return accountId; }
Customer* Account::getOwner() const { return owner; }
AccountPlan* Account::getPlan() const { return plan; }
double Account::getBalance() const { return balance; }
int Account::getHistoryCount() const { return historyCount; }
int Account::getHistoryCapacity() const { return historyCapacity; }
void Account::setOwner(Customer* accountOwner) { owner = accountOwner; }
void Account::setPlan(AccountPlan* accountPlan) { plan = accountPlan; }

bool Account::addTransaction(Transaction* t) {
    if (t == nullptr) return false;
    for (int i = 0; i < historyCount; i++) {
        if (history[i] == t) return false;
    }
    if (historyCount == historyCapacity) {
        Transaction** bigger = new Transaction*[historyCapacity * 2];
        for (int i = 0; i < historyCount; i++) {
            bigger[i] = history[i];
        }
        delete[] history;
        history = bigger;
        historyCapacity *= 2;
    }
    history[historyCount] = t;
    historyCount++;
    return true;
}

double Account::getAvailableBalance() const {
    double overdraft = 0;
    if (owner != nullptr) {
        overdraft = owner->getOverdraftLimit();
    }
    return balance + overdraft;
}

bool Account::canWithdraw(double totalAmount) const {
    return totalAmount > 0 && totalAmount <= getAvailableBalance();
}

Account& Account::operator+=(double amount) {
    if (amount > 0) balance += amount;
    return *this;
}

Account& Account::operator-=(double amount) {
    if (amount > 0) balance -= amount;
    return *this;
}

double Account::calculateYearlyInterest() const {
    if (balance <= 0 || plan == nullptr) return 0;
    return balance * plan->getInterestRate() / 100;
}

void Account::printStatement() const {
    cout << "Statement for account " << accountId << endl;
    if (historyCount == 0) {
        cout << "No transactions yet." << endl;
    }
    for (int i = 0; i < historyCount; i++) {
        cout << *history[i] << endl;
    }
    cout << "Balance: " << balance << " EGP" << endl;
}

bool Account::isOwnedBy(const Customer* customer) const {
    return owner == customer;
}

ostream& operator<<(ostream& out, const Account& a) {
    out << "Account " << a.accountId << " | owner: ";
    if (a.owner != nullptr) {
        out << a.owner->getName();
    } else {
        out << "none";
    }
    out << " | plan: ";
    if (a.plan != nullptr) {
        out << a.plan->getName();
    } else {
        out << "none";
    }
    out << " | balance: " << a.balance << " EGP"
        << " | yearly interest: " << a.calculateYearlyInterest() << " EGP"
        << " | transactions: " << a.historyCount;
    return out;
}
