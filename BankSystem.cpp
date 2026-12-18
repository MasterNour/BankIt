/*
    Team members:
    1- Ahmed Mohamed Mahmoud Abdelkader - 78250344
    2- Nour Eldin Mahmoud - 78250276
    3- Mostafa Mohammed Eid Khalil - 78250265
    4- Youssef Amr Attia - 78250300
*/
#include <iostream>
#include "BankSystem.h"
using namespace std;

// creates the arrays and the 4 sample plans (plan 1 is the student plan)
BankSystem::BankSystem()
{
    customers = new Customer*[100];
    plans = new AccountPlan*[50];
    accounts = new Account*[100];
    transactions = new Transaction*[300];
    customerCount = 0;
    planCount = 0;
    accountCount = 0;
    transactionCount = 0;
    nextCustomerId = 1;
    nextPlanId = 1;
    nextAccountId = 1;
    nextTransactionId = 1;

    plans[planCount++] = new AccountPlan(nextPlanId++, "Student Starter", AccountType::STUDENT, 2.0, 1.0, 100.0);
    plans[planCount++] = new AccountPlan(nextPlanId++, "Gold Savings", AccountType::SAVINGS, 4.5, 5.0, 5000.0);
    plans[planCount++] = new AccountPlan(nextPlanId++, "Silver Savings", AccountType::SAVINGS, 3.0, 3.0, 1000.0);
    plans[planCount++] = new AccountPlan(nextPlanId++, "Basic Current", AccountType::CURRENT, 0.0, 10.0, 500.0);
}

// deletes every object first and then the arrays
BankSystem::~BankSystem()
{
    for (int i = 0; i < transactionCount; i++) delete transactions[i];
    for (int i = 0; i < accountCount; i++) delete accounts[i];
    for (int i = 0; i < planCount; i++) delete plans[i];
    for (int i = 0; i < customerCount; i++) delete customers[i];
    delete[] transactions;
    delete[] accounts;
    delete[] plans;
    delete[] customers;
}

// reads a number, a wrong input gives 0 and -1 means the input ended
int BankSystem::readInt()
{
    int value;
    if (!(cin >> value))
    {
        if (cin.eof()) return -1;
        cin.clear();
        cin.ignore(10000, '\n');
        return 0;
    }
    cin.ignore(10000, '\n');
    return value;
}

// same as readInt but for amounts
double BankSystem::readDouble()
{
    double value;
    if (!(cin >> value))
    {
        if (cin.eof()) return 0;
        cin.clear();
        cin.ignore(10000, '\n');
        return 0;
    }
    cin.ignore(10000, '\n');
    return value;
}

string BankSystem::readLine()
{
    string text;
    getline(cin, text);
    return text;
}

// asks for day, month and year and checks the date (R8)
bool BankSystem::readDate(Date& date)
{
    cout << "Day: ";
    int day = readInt();
    cout << "Month: ";
    int month = readInt();
    cout << "Year: ";
    int year = readInt();
    date = Date(day, month, year);
    if (!date.isValid())
    {
        cout << "Invalid date. Day 1-31, month 1-12, year 2020-2035." << endl;
        return false;
    }
    return true;
}

// works with any Person, displayInfo() decides what to print
void BankSystem::printPerson(const Person* p) const
{
    p->displayInfo();
}

// the find functions return nullptr when nothing matches
Customer* BankSystem::findCustomer(int id)
{
    for (int i = 0; i < customerCount; i++)
        if (customers[i]->getPersonId() == id) return customers[i];
    return nullptr;
}

Account* BankSystem::findAccount(int id)
{
    for (int i = 0; i < accountCount; i++)
        if (accounts[i]->getAccountId() == id) return accounts[i];
    return nullptr;
}

AccountPlan* BankSystem::findPlan(int id)
{
    for (int i = 0; i < planCount; i++)
        if (plans[i]->getPlanId() == id) return plans[i];
    return nullptr;
}

Transaction* BankSystem::findTransaction(int id)
{
    for (int i = 0; i < transactionCount; i++)
        if (transactions[i]->getTransactionId() == id) return transactions[i];
    return nullptr;
}

// creates a Customer or a PremiumCustomer
void BankSystem::registerCustomer()
{
    if (customerCount == 100)
    {
        cout << "The system is full, no more customers can be registered." << endl;
        return;
    }
    cout << "Name: ";
    string name = readLine();
    cout << "City: ";
    string city = readLine();
    if (name == "" || city == "")
    {
        cout << "Name and city cannot be empty." << endl;
        return;
    }
    cout << "Occupation (1 Student, 2 Employee, 3 Self employed, 4 Retired): ";
    int occupation = readInt();
    if (occupation < 1 || occupation > 4)
    {
        cout << "Invalid occupation." << endl;
        return;
    }
    cout << "Type (1 Standard, 2 Premium): ";
    int type = readInt();
    if (type != 1 && type != 2)
    {
        cout << "Invalid customer type." << endl;
        return;
    }

    Customer* c;
    if (type == 2)
    {
        Customer basic(nextCustomerId, name, city, numberToOccupation(occupation));
        c = new PremiumCustomer(basic);
    }
    else
    {
        c = new Customer(nextCustomerId, name, city, numberToOccupation(occupation));
    }
    nextCustomerId++;
    customers[customerCount++] = c;
    cout << "Customer registered with ID " << c->getPersonId() << "." << endl;
}

// checks R1 to R3, creates the account and its first DEPOSIT
void BankSystem::openAccount()
{
    cout << "Customer ID: ";
    Customer* c = findCustomer(readInt());
    if (c == nullptr)
    {
        cout << "Customer not found." << endl;
        return;
    }
    cout << "Plan ID: ";
    AccountPlan* p = findPlan(readInt());
    if (p == nullptr)
    {
        cout << "Plan not found." << endl;
        return;
    }
    cout << "Opening deposit: ";
    double deposit = readDouble();

    if (accountCount == 100 || transactionCount == 300)
    {
        cout << "The system is full, the account cannot be created." << endl;
        return;
    }
    if (!c->canOpenAccount())
    {
        cout << "A customer can own at most 3 accounts." << endl;
        return;
    }
    if (p->getType() == AccountType::STUDENT && c->getOccupation() != Occupation::STUDENT)
    {
        cout << "Only students can open a student plan." << endl;
        return;
    }
    if (deposit <= 0)
    {
        cout << "The amount must be greater than zero." << endl;
        return;
    }
    if (deposit < p->getMinOpeningDeposit())
    {
        cout << "The opening deposit must be at least " << p->getMinOpeningDeposit() << " EGP." << endl;
        return;
    }

    Account* a = new Account(nextAccountId++, c, p, deposit);
    Transaction* t = new Transaction(nextTransactionId++, TransactionType::DEPOSIT, deposit, a, nullptr, Date());
    accounts[accountCount++] = a;
    transactions[transactionCount++] = t;
    a->addTransaction(t);
    c->addAccount();
    rewardOwner(a);
    cout << "Account opened." << endl;
    cout << *a << endl;
}

// anyone can deposit into any account
void BankSystem::depositMoney()
{
    cout << "Account ID: ";
    Account* a = findAccount(readInt());
    if (a == nullptr)
    {
        cout << "Account not found." << endl;
        return;
    }
    cout << "Amount: ";
    double amount = readDouble();
    if (amount <= 0)
    {
        cout << "The amount must be greater than zero." << endl;
        return;
    }
    Date date;
    if (!readDate(date)) return;
    if (transactionCount == 300)
    {
        cout << "The system is full, the transaction cannot be created." << endl;
        return;
    }

    Transaction* t = new Transaction(nextTransactionId++, TransactionType::DEPOSIT, amount, a, nullptr, date);
    transactions[transactionCount++] = t;
    a->addTransaction(t);
    *a += amount;
    rewardOwner(a);
    cout << *t << endl;
}

// only the owner can withdraw, amount plus fee must fit in the available balance
void BankSystem::withdrawMoney()
{
    cout << "Customer ID: ";
    Customer* c = findCustomer(readInt());
    if (c == nullptr)
    {
        cout << "Customer not found." << endl;
        return;
    }
    cout << "Account ID: ";
    Account* a = findAccount(readInt());
    if (a == nullptr)
    {
        cout << "Account not found." << endl;
        return;
    }
    cout << "Amount: ";
    double amount = readDouble();
    Date date;
    if (!readDate(date)) return;

    if (!a->isOwnedBy(c))
    {
        cout << "Only the account owner can withdraw." << endl;
        return;
    }
    if (amount <= 0)
    {
        cout << "The amount must be greater than zero." << endl;
        return;
    }
    if (transactionCount == 300)
    {
        cout << "The system is full, the transaction cannot be created." << endl;
        return;
    }

    Transaction* t = new Transaction(nextTransactionId, TransactionType::WITHDRAWAL, amount, a, nullptr, date);
    if (!a->canWithdraw(t->calculateTotalAmount()))
    {
        cout << "Not enough balance. Amount plus fee is " << t->calculateTotalAmount()
             << " EGP, available is " << a->getAvailableBalance() << " EGP." << endl;
        delete t;
        return;
    }
    nextTransactionId++;
    transactions[transactionCount++] = t;
    a->addTransaction(t);
    *a -= t->calculateTotalAmount();
    rewardOwner(a);
    cout << *t << endl;
}

// checks all the rules first and only then moves the money
void BankSystem::transferMoney()
{
    cout << "Customer ID: ";
    Customer* c = findCustomer(readInt());
    if (c == nullptr)
    {
        cout << "Customer not found." << endl;
        return;
    }
    cout << "Source account ID: ";
    Account* source = findAccount(readInt());
    if (source == nullptr)
    {
        cout << "Source account not found." << endl;
        return;
    }
    cout << "Target account ID: ";
    Account* target = findAccount(readInt());
    if (target == nullptr)
    {
        cout << "Target account not found." << endl;
        return;
    }
    cout << "Amount: ";
    double amount = readDouble();
    Date date;
    if (!readDate(date)) return;

    if (source == target)
    {
        cout << "The source and target must be two different accounts." << endl;
        return;
    }
    if (!source->isOwnedBy(c))
    {
        cout << "Only the account owner can transfer." << endl;
        return;
    }
    if (amount <= 0)
    {
        cout << "The amount must be greater than zero." << endl;
        return;
    }
    if (transactionCount == 300)
    {
        cout << "The system is full, the transaction cannot be created." << endl;
        return;
    }

    Transaction* t = new Transaction(nextTransactionId, TransactionType::TRANSFER, amount, source, target, date);
    if (!source->canWithdraw(t->calculateTotalAmount()))
    {
        cout << "Not enough balance. Amount plus fee is " << t->calculateTotalAmount()
             << " EGP, available is " << source->getAvailableBalance() << " EGP." << endl;
        delete t;
        return;
    }
    if (isDuplicateTransfer(*t))
    {
        cout << "This transfer is a duplicate of a completed transfer." << endl;
        delete t;
        return;
    }
    nextTransactionId++;
    transactions[transactionCount++] = t;
    source->addTransaction(t);
    target->addTransaction(t);
    *source -= t->calculateTotalAmount();
    *target += amount;
    rewardOwner(source);
    cout << *t << endl;
}

// R10: source gets amount plus fee back, target gives the amount back
void BankSystem::reverseTransfer()
{
    cout << "Customer ID: ";
    Customer* c = findCustomer(readInt());
    if (c == nullptr)
    {
        cout << "Customer not found." << endl;
        return;
    }
    cout << "Transaction ID: ";
    Transaction* t = findTransaction(readInt());
    if (t == nullptr)
    {
        cout << "Transaction not found." << endl;
        return;
    }
    if (t->getType() != TransactionType::TRANSFER || t->getStatus() != TransactionStatus::COMPLETED)
    {
        cout << "Only a completed transfer can be reversed." << endl;
        return;
    }
    if (!t->getAccount()->isOwnedBy(c))
    {
        cout << "Only the account owner can reverse." << endl;
        return;
    }
    if (!t->getTargetAccount()->canWithdraw(t->getAmount()))
    {
        cout << "The target account cannot pay the amount back." << endl;
        return;
    }
    *t->getAccount() += t->calculateTotalAmount();
    *t->getTargetAccount() -= t->getAmount();
    t->reverse();
    cout << *t << endl;
}

void BankSystem::viewPlans()
{
    for (int i = 0; i < planCount; i++)
        plans[i]->displayPlan();
}

void BankSystem::viewAllAccounts()
{
    if (accountCount == 0)
    {
        cout << "There are no accounts yet." << endl;
        return;
    }
    for (int i = 0; i < accountCount; i++)
        cout << *accounts[i] << endl;
}

void BankSystem::viewStatement()
{
    cout << "Account ID: ";
    Account* a = findAccount(readInt());
    if (a == nullptr)
    {
        cout << "Account not found." << endl;
        return;
    }
    a->printStatement();
}

// loops over the customers through Person pointers (polymorphism)
void BankSystem::displayAllCustomers() const
{
    if (customerCount == 0)
    {
        cout << "There are no customers yet." << endl;
        return;
    }
    for (int i = 0; i < customerCount; i++)
        printPerson(customers[i]);
}

// R9: a completed transfer equal to this one already exists
bool BankSystem::isDuplicateTransfer(const Transaction& t) const
{
    for (int i = 0; i < transactionCount; i++)
    {
        Transaction* old = transactions[i];
        if (old->getType() == TransactionType::TRANSFER && old->getStatus() == TransactionStatus::COMPLETED && *old == t)
            return true;
    }
    return false;
}

// gives the owner a point, only premium customers actually keep it
void BankSystem::rewardOwner(const Account* a)
{
    if (a != nullptr && a->getOwner() != nullptr)
        a->getOwner()->addRewardPoint();
}

// main menu loop
void BankSystem::run()
{
    int choice = 0;
    while (choice != 11 && choice != -1)
    {
        cout << endl;
        cout << "===== BankIt =====" << endl;
        cout << "1. Register Customer" << endl;
        cout << "2. Open an Account" << endl;
        cout << "3. Deposit Money" << endl;
        cout << "4. Withdraw Money" << endl;
        cout << "5. Transfer Money" << endl;
        cout << "6. Reverse a Transfer" << endl;
        cout << "7. View Account Plans" << endl;
        cout << "8. View All Accounts" << endl;
        cout << "9. View Account Statement" << endl;
        cout << "10. View All Customers" << endl;
        cout << "11. Exit" << endl;
        cout << "Choice: ";
        choice = readInt();

        switch (choice)
        {
        case 1: registerCustomer(); break;
        case 2: openAccount(); break;
        case 3: depositMoney(); break;
        case 4: withdrawMoney(); break;
        case 5: transferMoney(); break;
        case 6: reverseTransfer(); break;
        case 7: viewPlans(); break;
        case 8: viewAllAccounts(); break;
        case 9: viewStatement(); break;
        case 10: displayAllCustomers(); break;
        case 11: cout << "Goodbye." << endl; break;
        case -1: break;
        default: cout << "Invalid choice, please pick a number from 1 to 11." << endl;
        }
    }
}
