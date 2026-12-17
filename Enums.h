#ifndef ENUMS_H
#define ENUMS_H

#include <string>

enum class AccountType { SAVINGS, CURRENT, STUDENT };
enum class Occupation { STUDENT, EMPLOYEE, SELF_EMPLOYED, RETIRED };
enum class TransactionType { DEPOSIT, WITHDRAWAL, TRANSFER };
enum class TransactionStatus { COMPLETED, REVERSED };

inline std::string accountTypeToString(AccountType type) {
    if (type == AccountType::SAVINGS) return "SAVINGS";
    if (type == AccountType::CURRENT) return "CURRENT";
    return "STUDENT";
}

inline AccountType stringToAccountType(const std::string& text) {
    if (text == "2" || text == "CURRENT") return AccountType::CURRENT;
    if (text == "3" || text == "STUDENT") return AccountType::STUDENT;
    return AccountType::SAVINGS;
}

inline std::string occupationToString(Occupation occupation) {
    if (occupation == Occupation::STUDENT) return "STUDENT";
    if (occupation == Occupation::EMPLOYEE) return "EMPLOYEE";
    if (occupation == Occupation::SELF_EMPLOYED) return "SELF_EMPLOYED";
    return "RETIRED";
}

inline Occupation stringToOccupation(const std::string& text) {
    if (text == "2" || text == "EMPLOYEE") return Occupation::EMPLOYEE;
    if (text == "3" || text == "SELF_EMPLOYED") return Occupation::SELF_EMPLOYED;
    if (text == "4" || text == "RETIRED") return Occupation::RETIRED;
    return Occupation::STUDENT;
}

inline std::string transactionTypeToString(TransactionType type) {
    if (type == TransactionType::DEPOSIT) return "DEPOSIT";
    if (type == TransactionType::WITHDRAWAL) return "WITHDRAWAL";
    return "TRANSFER";
}

inline TransactionType stringToTransactionType(const std::string& text) {
    if (text == "2" || text == "WITHDRAWAL") return TransactionType::WITHDRAWAL;
    if (text == "3" || text == "TRANSFER") return TransactionType::TRANSFER;
    return TransactionType::DEPOSIT;
}

inline std::string transactionStatusToString(TransactionStatus status) {
    if (status == TransactionStatus::REVERSED) return "REVERSED";
    return "COMPLETED";
}

inline TransactionStatus stringToTransactionStatus(const std::string& text) {
    if (text == "2" || text == "REVERSED") return TransactionStatus::REVERSED;
    return TransactionStatus::COMPLETED;
}

#endif
