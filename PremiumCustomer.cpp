/*
    Team members:
    1- Ahmed Mohamed Mahmoud Abdelkader - 78250344
    2- Nour Eldin Mahmoud - 78250276
    3- Mostafa Mohammed Eid Khalil - 78250265
    4- Youssef Amr Attia - 78250300
*/
#include <string>
#include <iostream>
#include "PremiumCustomer.h"
using namespace std;

PremiumCustomer::PremiumCustomer() : Customer()
{
    overdraftLimit = 5000;
    rewardPoints = 0;
}
PremiumCustomer::PremiumCustomer(int id, string n, string c, Occupation o , int a , double l , int r) : Customer(id , n , c , o , a)
{
    overdraftLimit = l;
    rewardPoints = r;
}
// builds a premium customer from an existing customer
PremiumCustomer::PremiumCustomer(const Customer& c, double l)
    : Customer(c.getPersonId(), c.getName(), c.getCity(), c.getOccupation() , c.getAccountsOpened () )
{
    setAccountsOpened(c.getAccountsOpened());
    overdraftLimit = l;
    rewardPoints = 0;
}

// prints the customer line then the premium extras
void PremiumCustomer::displayInfo() const
{
    Customer::displayInfo();
    cout << "ID: " << personId << " | " << name << " | " << city << " | " << getRole()
    << " | " << occupationToString(occupation) << " | Accounts: " << accountsOpened <<" | Overdraft limit: " 
    << overdraftLimit << " EGP | Reward points: " << rewardPoints << endl;
}

string PremiumCustomer::getRole() const
{
    return "Premium";
}

// this is what lets a premium account go below zero
double PremiumCustomer::getOverdraftLimit() const
{
    return overdraftLimit;
}

// premium customers earn one point per completed operation
void PremiumCustomer::addRewardPoint()
{
    rewardPoints++;
}

int PremiumCustomer::getRewardPoints() const { return rewardPoints; }
void PremiumCustomer::setOverdraftLimit(double l) { overdraftLimit = l; }
void PremiumCustomer::setRewardPoints(int r) { rewardPoints = r; }
