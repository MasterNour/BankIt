/*
    Team members:
    1- Ahmed Mohamed Mahmoud Abdelkader - 78250344
    2- Nour Eldin Mahmoud - 78250276
    3- Mostafa Mohammed Eid Khalil - 78250265
    4- Youssef Amr Attia - 78250300
*/
#include <string>
#include <iostream>
#include "Customer.h"
using namespace std;

Customer::Customer() : Person()
{
    occupation = Occupation::STUDENT;
    accountsOpened = 0;
}

Customer::Customer(int id, string n, string c, Occupation o , int a) : Person(id, n, c)
{
    occupation = o;
    accountsOpened = a;
}

// prints the customer on one line, getRole() tells us if it is Customer or Premium
void Customer::displayInfo() const
{
    cout << "ID: " << personId << " | " << name << " | " << city << " | " << getRole()
         << " | " << occupationToString(occupation) << " | Accounts: " << accountsOpened << endl;
}

string Customer::getRole() const
{
    return "Customer";
}

// a customer can own at most 3 accounts
bool Customer::canOpenAccount() const
{
    return accountsOpened < 3;
}

void Customer::addAccount()
{
    accountsOpened++;
}

// normal customers have no overdraft, PremiumCustomer overrides this
double Customer::getOverdraftLimit() const
{
    return 0;
}

// normal customers do not earn points, PremiumCustomer overrides this
void Customer::addRewardPoint()
{
}

Occupation Customer::getOccupation() const { return occupation; }
int Customer::getAccountsOpened() const { return accountsOpened; }
void Customer::setOccupation(Occupation o) { occupation = o; }
void Customer::setAccountsOpened(int count) { accountsOpened = count; }
