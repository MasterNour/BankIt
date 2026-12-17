#ifndef PREMIUMCUSTOMER_H
#define PREMIUMCUSTOMER_H

#include "Customer.h"

class PremiumCustomer : public Customer {
private:
    double overdraftLimit;
    int rewardPoints;

public:
    PremiumCustomer();
    PremiumCustomer(int id, const std::string& personName, const std::string& personCity,
                    Occupation occ, double limit = 5000);
    PremiumCustomer(const Customer& c, double limit);

    void displayInfo() const override;
    std::string getRole() const override;
    double getOverdraftLimit() const override;
    void addRewardPoint() override;

    int getRewardPoints() const;
    void setOverdraftLimit(double limit);
};

#endif
