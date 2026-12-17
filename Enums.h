#pragma once
#include <string>
using namespace std;

enum class AccountType { SAVINGS, CURRENT, STUDENT };
enum class Occupation { STUDENT, EMPLOYEE, SELF_EMPLOYED, RETIRED };
enum class TransactionType { DEPOSIT, WITHDRAWAL, TRANSFER };
enum class TransactionStatus { COMPLETED, REVERSED };

inline string accountTypeToString(AccountType type)
{
    if (type == AccountType::SAVINGS) return "SAVINGS";
    if (type == AccountType::CURRENT) return "CURRENT";
    return "STUDENT";
}

inline AccountType stringToAccountType(const string& text)
{
    if (text == "SAVINGS") return AccountType::SAVINGS;
    if (text == "CURRENT") return AccountType::CURRENT;
    return AccountType::STUDENT;
}

inline string occupationToString(Occupation occupation)
{
    if (occupation == Occupation::STUDENT) return "STUDENT";
    if (occupation == Occupation::EMPLOYEE) return "EMPLOYEE";
    if (occupation == Occupation::SELF_EMPLOYED) return "SELF_EMPLOYED";
    return "RETIRED";
}

inline Occupation numberToOccupation(int number)
{
    if (number == 1) return Occupation::STUDENT;
    if (number == 2) return Occupation::EMPLOYEE;
    if (number == 3) return Occupation::SELF_EMPLOYED;
    return Occupation::RETIRED;
}

inline string transactionTypeToString(TransactionType type)
{
    if (type == TransactionType::DEPOSIT) return "DEPOSIT";
    if (type == TransactionType::WITHDRAWAL) return "WITHDRAWAL";
    return "TRANSFER";
}

inline TransactionType stringToTransactionType(const string& text)
{
    if (text == "DEPOSIT") return TransactionType::DEPOSIT;
    if (text == "WITHDRAWAL") return TransactionType::WITHDRAWAL;
    return TransactionType::TRANSFER;
}

inline string transactionStatusToString(TransactionStatus status)
{
    if (status == TransactionStatus::COMPLETED) return "COMPLETED";
    return "REVERSED";
}

inline TransactionStatus stringToTransactionStatus(const string& text)
{
    if (text == "REVERSED") return TransactionStatus::REVERSED;
    return TransactionStatus::COMPLETED;
}
