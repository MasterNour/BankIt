#ifndef BANKSYSTEM_H
#define BANKSYSTEM_H
#include <string>
#include "Customer.h"
#include "PremiumCustomer.h"
#include "AccountPlan.h"
#include "Account.h"
#include "Transaction.h"
#include "Date.h"
using namespace std;

class BankSystem
{
private:
    Customer** customers;
    AccountPlan** plans;
    Account** accounts;
    Transaction** transactions;
    int customerCount;
    int planCount;
    int accountCount;
    int transactionCount;
    int nextCustomerId;
    int nextPlanId;
    int nextAccountId;
    int nextTransactionId;

    int readInt();
    double readDouble();
    string readLine();
    bool readDate(Date& date);
    void printPerson(const Person* p) const;

public:
    BankSystem();
    ~BankSystem();

    Customer* findCustomer(int id);
    Account* findAccount(int id);
    AccountPlan* findPlan(int id);
    Transaction* findTransaction(int id);

    void registerCustomer();
    void openAccount();
    void depositMoney();
    void withdrawMoney();
    void transferMoney();
    void reverseTransfer();
    void viewPlans();
    void viewAllAccounts();
    void viewStatement();
    void displayAllCustomers() const;

    bool isDuplicateTransfer(const Transaction& t) const;
    void rewardOwner(const Account* a);

    void run();
};

#endif
