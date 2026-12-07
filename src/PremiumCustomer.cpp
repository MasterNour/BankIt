#include "PremiumCustomer.h"
using namespace std;

class PremiumCustomer : public customer {
    private:
        double premiumBalance;
        double interestRate;

    public:
        PremiumCustomer(int id, const string &name, const string &email, const string &phone, double initialBalance, double rate)
            : customer(id, name, email, phone), premiumBalance(initialBalance), interestRate(rate) {}

        void addPremiumBalance(double amount) {
            if (amount > 0) {
                premiumBalance += amount;
            } else {
                cout << "Amount must be positive." << endl;
            }
        }

        void applyInterest() {
            premiumBalance += premiumBalance * interestRate;
        }

        double getPremiumBalance() const {
            return premiumBalance;
        }

        double getInterestRate() const {
            return interestRate;
        }
};
