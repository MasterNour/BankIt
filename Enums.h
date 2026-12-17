#ifndef ENUMS_H
#define ENUMS_H

#include <string>
using namespace std;

enum class AccountType { SAVINGS, CURRENT, STUDENT };
enum class Occupation { STUDENT, EMPLOYEE, SELF_EMPLOYED, RETIRED };
enum class TransactionType { DEPOSIT, WITHDRAWAL, TRANSFER };
enum class TransactionStatus { COMPLETED, REVERSED };

string accountTypeToString(AccountType type);
AccountType stringToAccountType(const string& text);
string occupationToString(Occupation occupation);
Occupation stringToOccupation(const string& text);
string transactionTypeToString(TransactionType type);
TransactionType stringToTransactionType(const string& text);
string transactionStatusToString(TransactionStatus status);
TransactionStatus stringToTransactionStatus(const string& text);

#endif
