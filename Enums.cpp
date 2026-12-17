#include "Enums.h"
using namespace std;

string accountTypeToString(AccountType type) {
    if (type == AccountType::SAVINGS) return "SAVINGS";
    if (type == AccountType::CURRENT) return "CURRENT";
    return "STUDENT";
}

AccountType stringToAccountType(const string& text) {
    if (text == "2" || text == "CURRENT") return AccountType::CURRENT;
    if (text == "3" || text == "STUDENT") return AccountType::STUDENT;
    return AccountType::SAVINGS;
}

string occupationToString(Occupation occupation) {
    if (occupation == Occupation::STUDENT) return "STUDENT";
    if (occupation == Occupation::EMPLOYEE) return "EMPLOYEE";
    if (occupation == Occupation::SELF_EMPLOYED) return "SELF_EMPLOYED";
    return "RETIRED";
}

Occupation stringToOccupation(const string& text) {
    if (text == "2" || text == "EMPLOYEE") return Occupation::EMPLOYEE;
    if (text == "3" || text == "SELF_EMPLOYED") return Occupation::SELF_EMPLOYED;
    if (text == "4" || text == "RETIRED") return Occupation::RETIRED;
    return Occupation::STUDENT;
}

string transactionTypeToString(TransactionType type) {
    if (type == TransactionType::DEPOSIT) return "DEPOSIT";
    if (type == TransactionType::WITHDRAWAL) return "WITHDRAWAL";
    return "TRANSFER";
}

TransactionType stringToTransactionType(const string& text) {
    if (text == "2" || text == "WITHDRAWAL") return TransactionType::WITHDRAWAL;
    if (text == "3" || text == "TRANSFER") return TransactionType::TRANSFER;
    return TransactionType::DEPOSIT;
}

string transactionStatusToString(TransactionStatus status) {
    if (status == TransactionStatus::REVERSED) return "REVERSED";
    return "COMPLETED";
}

TransactionStatus stringToTransactionStatus(const string& text) {
    if (text == "2" || text == "REVERSED") return TransactionStatus::REVERSED;
    return TransactionStatus::COMPLETED;
}
