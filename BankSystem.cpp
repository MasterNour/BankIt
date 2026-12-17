#include "BankSystem.h"
#include "Person.h"
#include "Customer.h"
#include "PremiumCustomer.h"
#include "AccountPlan.h"
#include "Account.h"
#include "Transaction.h"
#include "Date.h"
#include "Enums.h"
#include <iostream>
#include <string>
#include <ctime>

using namespace std;

const int MAX_CUSTOMERS = 100;
const int MAX_PLANS = 50;
const int MAX_ACCOUNTS = 100;
const int MAX_TRANSACTIONS = 300;

static bool readInt(const string& prompt, int& value) {
    cout << prompt;
    if (!(cin >> value)) {
        if (!cin.eof()) {
            cin.clear();
            cin.ignore(10000, '\n');
        }
        cout << "Invalid input." << endl;
        return false;
    }
    cin.ignore(10000, '\n');
    return true;
}

static bool readDouble(const string& prompt, double& value) {
    cout << prompt;
    if (!(cin >> value)) {
        if (!cin.eof()) {
            cin.clear();
            cin.ignore(10000, '\n');
        }
        cout << "Invalid input." << endl;
        return false;
    }
    cin.ignore(10000, '\n');
    return true;
}

static bool readText(const string& prompt, string& text) {
    cout << prompt;
    if (!getline(cin, text) || text.find_first_not_of(' ') == string::npos) {
        cout << "Invalid input." << endl;
        return false;
    }
    return true;
}

static bool readDate(Date& date) {
    int day, month, year;
    if (!readInt("Day: ", day) || !readInt("Month: ", month) || !readInt("Year: ", year)) {
        return false;
    }
    date = Date(day, month, year);
    return true;
}

static void showPerson(const Person* person) {
    person->displayInfo();
}

BankSystem::BankSystem() {
    customers = new Customer*[MAX_CUSTOMERS];
    plans = new AccountPlan*[MAX_PLANS];
    accounts = new Account*[MAX_ACCOUNTS];
    transactions = new Transaction*[MAX_TRANSACTIONS];

    customerCount = 0;
    planCount = 0;
    accountCount = 0;
    transactionCount = 0;

    nextCustomerId = 1;
    nextPlanId = 1;
    nextAccountId = 1;
    nextTransactionId = 1;

    plans[planCount++] = new AccountPlan(nextPlanId++, "Student Saver", AccountType::STUDENT, 2.0, 1.0, 100);
    plans[planCount++] = new AccountPlan(nextPlanId++, "Gold Savings", AccountType::SAVINGS, 4.5, 5.0, 5000);
    plans[planCount++] = new AccountPlan(nextPlanId++, "Basic Current", AccountType::CURRENT, 0.5, 2.0, 500);
    plans[planCount++] = new AccountPlan(nextPlanId++, "Silver Savings", AccountType::SAVINGS, 3.0, 3.0, 1000);
}

BankSystem::~BankSystem() {
    for (int i = 0; i < transactionCount; i++) delete transactions[i];
    for (int i = 0; i < accountCount; i++) delete accounts[i];
    for (int i = 0; i < customerCount; i++) delete customers[i];
    for (int i = 0; i < planCount; i++) delete plans[i];
    delete[] transactions;
    delete[] accounts;
    delete[] customers;
    delete[] plans;
}

Customer* BankSystem::findCustomer(int id) const {
    for (int i = 0; i < customerCount; i++) {
        if (customers[i]->getPersonId() == id) return customers[i];
    }
    return nullptr;
}

Account* BankSystem::findAccount(int id) const {
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i]->getAccountId() == id) return accounts[i];
    }
    return nullptr;
}

AccountPlan* BankSystem::findPlan(int id) const {
    for (int i = 0; i < planCount; i++) {
        if (plans[i]->getPlanId() == id) return plans[i];
    }
    return nullptr;
}

Transaction* BankSystem::findTransaction(int id) const {
    for (int i = 0; i < transactionCount; i++) {
        if (transactions[i]->getTransactionId() == id) return transactions[i];
    }
    return nullptr;
}

void BankSystem::registerCustomer() {
    if (customerCount >= MAX_CUSTOMERS) {
        cout << "System full: cannot register more customers." << endl;
        return;
    }
    string name, city;
    int occupationChoice, typeChoice;
    if (!readText("Name: ", name) || !readText("City: ", city)) return;
    if (!readInt("Occupation (1 Student, 2 Employee, 3 Self-employed, 4 Retired): ", occupationChoice)) return;
    if (occupationChoice < 1 || occupationChoice > 4) {
        cout << "Invalid occupation." << endl;
        return;
    }
    if (!readInt("Customer type (1 Standard, 2 Premium): ", typeChoice)) return;
    if (typeChoice != 1 && typeChoice != 2) {
        cout << "Invalid customer type." << endl;
        return;
    }

    Occupation occupation = stringToOccupation(to_string(occupationChoice));
    if (typeChoice == 2) {
        customers[customerCount] = new PremiumCustomer(nextCustomerId, name, city, occupation);
    } else {
        customers[customerCount] = new Customer(nextCustomerId, name, city, occupation);
    }
    cout << "Customer registered (" << customers[customerCount]->getRole() << ") with ID "
         << nextCustomerId << "." << endl;
    customerCount++;
    nextCustomerId++;
}

void BankSystem::openAccount() {
    int customerId, planId;
    double deposit;
    if (!readInt("Customer ID: ", customerId) || !readInt("Plan ID: ", planId) ||
        !readDouble("Opening deposit: ", deposit)) return;

    Customer* customer = findCustomer(customerId);
    if (customer == nullptr) {
        cout << "Customer not found." << endl;
        return;
    }
    AccountPlan* plan = findPlan(planId);
    if (plan == nullptr) {
        cout << "Plan not found." << endl;
        return;
    }
    if (accountCount >= MAX_ACCOUNTS || transactionCount >= MAX_TRANSACTIONS) {
        cout << "System full: cannot create a new account." << endl;
        return;
    }
    if (!customer->canOpenAccount()) {
        cout << "This customer already has 3 accounts." << endl;
        return;
    }
    if (plan->getType() == AccountType::STUDENT && customer->getOccupation() != Occupation::STUDENT) {
        cout << "Only students can open a STUDENT plan." << endl;
        return;
    }
    if (deposit < plan->getMinOpeningDeposit()) {
        cout << "Opening deposit is below the plan minimum of " << plan->getMinOpeningDeposit() << " EGP." << endl;
        return;
    }
    time_t now = time(nullptr);
    tm* local = localtime(&now);
    Date date(local->tm_mday, local->tm_mon + 1, local->tm_year + 1900);
    if (!date.isValid()) {
        cout << "Invalid system date." << endl;
        return;
    }

    Account* account = new Account(nextAccountId, customer, plan, deposit);
    Transaction* t = new Transaction(nextTransactionId, TransactionType::DEPOSIT, deposit, account, nullptr, date);
    account->addTransaction(t);
    accounts[accountCount++] = account;
    transactions[transactionCount++] = t;
    customer->addAccount();
    cout << "Account " << nextAccountId << " opened." << endl;
    nextAccountId++;
    nextTransactionId++;
}

void BankSystem::depositMoney() {
    int accountId;
    double amount;
    Date date;
    if (!readInt("Account ID: ", accountId) || !readDouble("Amount: ", amount) || !readDate(date)) return;

    Account* account = findAccount(accountId);
    if (account == nullptr) {
        cout << "Account not found." << endl;
        return;
    }
    if (amount <= 0) {
        cout << "Amount must be greater than zero." << endl;
        return;
    }
    if (!date.isValid()) {
        cout << "Invalid date." << endl;
        return;
    }
    if (transactionCount >= MAX_TRANSACTIONS) {
        cout << "System full: cannot create a new transaction." << endl;
        return;
    }

    Transaction* t = new Transaction(nextTransactionId, TransactionType::DEPOSIT, amount, account, nullptr, date);
    *account += amount;
    account->addTransaction(t);
    transactions[transactionCount++] = t;
    nextTransactionId++;
    rewardOwner(account);
    cout << "Deposit done. New balance: " << account->getBalance() << " EGP" << endl;
}

void BankSystem::withdrawMoney() {
    int customerId, accountId;
    double amount;
    Date date;
    if (!readInt("Customer ID: ", customerId) || !readInt("Account ID: ", accountId) ||
        !readDouble("Amount: ", amount) || !readDate(date)) return;

    Customer* customer = findCustomer(customerId);
    if (customer == nullptr) {
        cout << "Customer not found." << endl;
        return;
    }
    Account* account = findAccount(accountId);
    if (account == nullptr) {
        cout << "Account not found." << endl;
        return;
    }
    if (!account->isOwnedBy(customer)) {
        cout << "Only the account owner can withdraw." << endl;
        return;
    }
    if (amount <= 0) {
        cout << "Amount must be greater than zero." << endl;
        return;
    }
    if (!date.isValid()) {
        cout << "Invalid date." << endl;
        return;
    }
    if (transactionCount >= MAX_TRANSACTIONS) {
        cout << "System full: cannot create a new transaction." << endl;
        return;
    }
    double total = amount + account->getPlan()->getTransactionFee();
    if (!account->canWithdraw(total)) {
        cout << "Not enough balance. Amount plus fee is " << total << " EGP, available "
             << account->getAvailableBalance() << " EGP." << endl;
        return;
    }

    Transaction* t = new Transaction(nextTransactionId, TransactionType::WITHDRAWAL, amount, account, nullptr, date);
    *account -= t->calculateTotalAmount();
    account->addTransaction(t);
    transactions[transactionCount++] = t;
    nextTransactionId++;
    rewardOwner(account);
    cout << "Withdrawal done. New balance: " << account->getBalance() << " EGP" << endl;
}

void BankSystem::transferMoney() {
    int customerId, sourceId, targetId;
    double amount;
    Date date;
    if (!readInt("Customer ID: ", customerId) || !readInt("Source account ID: ", sourceId) ||
        !readInt("Target account ID: ", targetId) || !readDouble("Amount: ", amount) ||
        !readDate(date)) return;

    Customer* customer = findCustomer(customerId);
    if (customer == nullptr) {
        cout << "Customer not found." << endl;
        return;
    }
    Account* source = findAccount(sourceId);
    if (source == nullptr) {
        cout << "Source account not found." << endl;
        return;
    }
    Account* target = findAccount(targetId);
    if (target == nullptr) {
        cout << "Target account not found." << endl;
        return;
    }
    if (source == target) {
        cout << "Source and target must be different accounts." << endl;
        return;
    }
    if (!source->isOwnedBy(customer)) {
        cout << "Only the owner of the source account can transfer." << endl;
        return;
    }
    if (amount <= 0) {
        cout << "Amount must be greater than zero." << endl;
        return;
    }
    if (!date.isValid()) {
        cout << "Invalid date." << endl;
        return;
    }
    if (transactionCount >= MAX_TRANSACTIONS) {
        cout << "System full: cannot create a new transaction." << endl;
        return;
    }
    double total = amount + source->getPlan()->getTransactionFee();
    if (!source->canWithdraw(total)) {
        cout << "Not enough balance. Amount plus fee is " << total << " EGP, available "
             << source->getAvailableBalance() << " EGP." << endl;
        return;
    }

    Transaction* t = new Transaction(nextTransactionId, TransactionType::TRANSFER, amount, source, target, date);
    if (isDuplicateTransfer(*t)) {
        delete t;
        cout << "Duplicate transfer refused." << endl;
        return;
    }
    *source -= t->calculateTotalAmount();
    *target += amount;
    source->addTransaction(t);
    target->addTransaction(t);
    transactions[transactionCount++] = t;
    nextTransactionId++;
    rewardOwner(source);
    cout << "Transfer done." << endl;
    cout << *t << endl;
}

void BankSystem::reverseTransfer() {
    int customerId, transactionId;
    if (!readInt("Customer ID: ", customerId) || !readInt("Transaction ID: ", transactionId)) return;

    Customer* customer = findCustomer(customerId);
    if (customer == nullptr) {
        cout << "Customer not found." << endl;
        return;
    }
    Transaction* t = findTransaction(transactionId);
    if (t == nullptr) {
        cout << "Transaction not found." << endl;
        return;
    }
    if (t->getType() != TransactionType::TRANSFER) {
        cout << "Only transfers can be reversed." << endl;
        return;
    }
    if (!t->getAccount()->isOwnedBy(customer)) {
        cout << "Only the owner of the source account can reverse a transfer." << endl;
        return;
    }
    if (t->getStatus() != TransactionStatus::COMPLETED) {
        cout << "This transfer is already reversed." << endl;
        return;
    }
    if (!t->getTargetAccount()->canWithdraw(t->getAmount())) {
        cout << "The target account cannot return the money." << endl;
        return;
    }

    *t->getAccount() += t->calculateTotalAmount();
    *t->getTargetAccount() -= t->getAmount();
    t->reverse();
    cout << "Transfer " << transactionId << " reversed." << endl;
}

void BankSystem::viewPlans() {
    for (int i = 0; i < planCount; i++) {
        plans[i]->displayPlan();
    }
}

void BankSystem::viewAllAccounts() {
    if (accountCount == 0) {
        cout << "No accounts yet." << endl;
    }
    for (int i = 0; i < accountCount; i++) {
        cout << *accounts[i] << endl;
    }
}

void BankSystem::viewStatement() {
    int accountId;
    if (!readInt("Account ID: ", accountId)) return;
    Account* account = findAccount(accountId);
    if (account == nullptr) {
        cout << "Account not found." << endl;
        return;
    }
    account->printStatement();
}

void BankSystem::displayAllCustomers() const {
    if (customerCount == 0) {
        cout << "No customers yet." << endl;
    }
    for (int i = 0; i < customerCount; i++) {
        showPerson(customers[i]);
    }
    cout << "Total persons created: " << Person::getTotalPersons() << endl;
}

bool BankSystem::isDuplicateTransfer(const Transaction& t) const {
    for (int i = 0; i < transactionCount; i++) {
        if (transactions[i]->getType() == TransactionType::TRANSFER &&
            transactions[i]->getStatus() == TransactionStatus::COMPLETED &&
            *transactions[i] == t) {
            return true;
        }
    }
    return false;
}

void BankSystem::rewardOwner(const Account* account) {
    if (account != nullptr && account->getOwner() != nullptr) {
        account->getOwner()->addRewardPoint();
    }
}
