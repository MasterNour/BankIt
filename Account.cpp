#include "Account.h"
#include "Customer.h"
#include "AccountPlan.h"
#include "Transaction.h"
using namespace std;

Account::Account()
{
    accountId = 0;
    owner = nullptr;
    plan = nullptr;
    balance = 0;
    historyCount = 0;
    historyCapacity = 2;
    history = new Transaction*[historyCapacity];
}

Account::Account(int id, Customer* o, AccountPlan* p, double openingDeposit)
{
    accountId = id;
    owner = o;
    plan = p;
    balance = openingDeposit;
    historyCount = 0;
    historyCapacity = 2;
    history = new Transaction*[historyCapacity];
}

Account::Account(const Account& other)
{
    accountId = other.accountId;
    owner = other.owner;
    plan = other.plan;
    balance = other.balance;
    historyCount = other.historyCount;
    historyCapacity = other.historyCapacity;
    history = new Transaction*[historyCapacity];
    for (int i = 0; i < historyCount; i++)
        history[i] = other.history[i];
}

Account& Account::operator=(const Account& other)
{
    if (this == &other) return *this;
    delete[] history;
    accountId = other.accountId;
    owner = other.owner;
    plan = other.plan;
    balance = other.balance;
    historyCount = other.historyCount;
    historyCapacity = other.historyCapacity;
    history = new Transaction*[historyCapacity];
    for (int i = 0; i < historyCount; i++)
        history[i] = other.history[i];
    return *this;
}

Account::~Account()
{
    delete[] history;
}

bool Account::addTransaction(Transaction* t)
{
    if (t == nullptr) return false;
    for (int i = 0; i < historyCount; i++)
        if (history[i] == t) return false;
    if (historyCount == historyCapacity)
    {
        int newCapacity = historyCapacity * 2;
        Transaction** bigger = new Transaction*[newCapacity];
        for (int i = 0; i < historyCount; i++)
            bigger[i] = history[i];
        delete[] history;
        history = bigger;
        historyCapacity = newCapacity;
    }
    history[historyCount] = t;
    historyCount++;
    return true;
}

double Account::getAvailableBalance() const
{
    if (owner == nullptr) return balance;
    return balance + owner->getOverdraftLimit();
}

bool Account::canWithdraw(double totalAmount) const
{
    return totalAmount > 0 && totalAmount <= getAvailableBalance();
}

Account& Account::operator+=(double amount)
{
    if (amount > 0) balance += amount;
    return *this;
}

Account& Account::operator-=(double amount)
{
    if (amount > 0) balance -= amount;
    return *this;
}

double Account::calculateYearlyInterest() const
{
    if (balance <= 0 || plan == nullptr) return 0;
    return balance * plan->getInterestRate() / 100;
}

void Account::printStatement() const
{
    cout << "Statement for account " << accountId << endl;
    if (historyCount == 0) cout << "No transactions yet." << endl;
    for (int i = 0; i < historyCount; i++)
        cout << *history[i] << endl;
    cout << "Balance: " << balance << " EGP" << endl;
}

bool Account::isOwnedBy(const Customer* c) const
{
    return owner == c;
}

ostream& operator<<(ostream& out, const Account& a)
{
    out << "Account " << a.accountId;
    if (a.owner != nullptr) out << " | Owner: " << a.owner->getName();
    if (a.plan != nullptr) out << " | Plan: " << a.plan->getName();
    out << " | Balance: " << a.balance << " EGP | Yearly interest: " << a.calculateYearlyInterest()
        << " EGP | Transactions: " << a.historyCount;
    return out;
}

int Account::getAccountId() const { return accountId; }
Customer* Account::getOwner() const { return owner; }
AccountPlan* Account::getPlan() const { return plan; }
double Account::getBalance() const { return balance; }
int Account::getHistoryCount() const { return historyCount; }
int Account::getHistoryCapacity() const { return historyCapacity; }
void Account::setAccountId(int id) { accountId = id; }
void Account::setOwner(Customer* o) { owner = o; }
void Account::setPlan(AccountPlan* p) { plan = p; }
void Account::setBalance(double b) { balance = b; }
