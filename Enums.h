/*
    Team members:
    1- Ahmed Mohamed Mahmoud Abdelkader - 78250344
    2- Nour Eldin Mahmoud - 78250276
    3- Mostafa Mohammed Eid Khalil - 78250265
    4- Youssef Amr Attia - 78250300
*/
#ifndef ENUMS_H
#define ENUMS_H
#include <string>
using namespace std;

// every enum has a function that turns it into text and one that turns text (or a menu number) back
enum class AccountType { SAVINGS, CURRENT, STUDENT };
enum class Occupation { STUDENT, EMPLOYEE, SELF_EMPLOYED, RETIRED };
enum class TransactionType { DEPOSIT, WITHDRAWAL, TRANSFER };
enum class TransactionStatus { COMPLETED, REVERSED };

static string accountTypeToString(AccountType type)
{
    if (type == AccountType::SAVINGS) return "SAVINGS";
    if (type == AccountType::CURRENT) return "CURRENT";
    return "STUDENT";
}

static AccountType stringToAccountType(const string& text)
{
    if (text == "SAVINGS") return AccountType::SAVINGS;
    if (text == "CURRENT") return AccountType::CURRENT;
    return AccountType::STUDENT;
}

static string occupationToString(Occupation occupation)
{
    if (occupation == Occupation::STUDENT) return "STUDENT";
    if (occupation == Occupation::EMPLOYEE) return "EMPLOYEE";
    if (occupation == Occupation::SELF_EMPLOYED) return "SELF_EMPLOYED";
    return "RETIRED";
}

static Occupation numberToOccupation(int number)
{
    if (number == 1) return Occupation::STUDENT;
    if (number == 2) return Occupation::EMPLOYEE;
    if (number == 3) return Occupation::SELF_EMPLOYED;
    return Occupation::RETIRED;
}

static string transactionTypeToString(TransactionType type)
{
    if (type == TransactionType::DEPOSIT) return "DEPOSIT";
    if (type == TransactionType::WITHDRAWAL) return "WITHDRAWAL";
    return "TRANSFER";
}

static TransactionType stringToTransactionType(const string& text)
{
    if (text == "DEPOSIT") return TransactionType::DEPOSIT;
    if (text == "WITHDRAWAL") return TransactionType::WITHDRAWAL;
    return TransactionType::TRANSFER;
}

static string transactionStatusToString(TransactionStatus status)
{
    if (status == TransactionStatus::COMPLETED) return "COMPLETED";
    return "REVERSED";
}

static TransactionStatus stringToTransactionStatus(const string& text)
{
    if (text == "REVERSED") return TransactionStatus::REVERSED;
    return TransactionStatus::COMPLETED;
}

#endif
