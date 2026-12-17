#ifndef BANKSYSTEM_H
#define BANKSYSTEM_H

class Customer;
class AccountPlan;
class Account;
class Transaction;

class BankSystem {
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

public:
    BankSystem();
    ~BankSystem();

    Customer* findCustomer(int id) const;
    Account* findAccount(int id) const;
    AccountPlan* findPlan(int id) const;
    Transaction* findTransaction(int id) const;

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
    void rewardOwner(const Account* account);
};

#endif
