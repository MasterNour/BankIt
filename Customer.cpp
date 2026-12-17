#include <iostream>
#include "Customer.h"
using namespace std;

Customer::Customer() : Person()
{
    occupation = Occupation::STUDENT;
    accountsOpened = 0;
}

Customer::Customer(int id, string n, string c, Occupation o) : Person(id, n, c)
{
    occupation = o;
    accountsOpened = 0;
}

void Customer::displayInfo() const
{
    cout << "ID: " << personId << " | " << name << " | " << city << " | " << getRole()
         << " | " << occupationToString(occupation) << " | Accounts: " << accountsOpened << endl;
}

string Customer::getRole() const
{
    return "Customer";
}

bool Customer::canOpenAccount() const
{
    return accountsOpened < 3;
}

void Customer::addAccount()
{
    accountsOpened++;
}

double Customer::getOverdraftLimit() const
{
    return 0;
}

void Customer::addRewardPoint()
{
}

Occupation Customer::getOccupation() const { return occupation; }
int Customer::getAccountsOpened() const { return accountsOpened; }
void Customer::setOccupation(Occupation o) { occupation = o; }
void Customer::setAccountsOpened(int count) { accountsOpened = count; }
