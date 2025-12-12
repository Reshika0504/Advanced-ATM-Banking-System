#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <fstream>
#include <regex>

using namespace std;

// Enum for account types
enum class AccountType {
    SAVINGS,
    CHECKING
};

// Enum for transaction types
enum class TransactionType {
    DEPOSIT,
    WITHDRAWAL,
    TRANSFER_IN,
    TRANSFER_OUT,
    INTEREST_CREDIT,
    FEE_DEBIT
};

// Logger class for transaction logging
class Logger {
private:
    static string logFile;
    
public:
    static void log(const string& message, const string& level = "INFO");
    static void logTransaction(const string& accountNum, const string& transaction);
    static void setLogFile(const string& filename);
};

// Input validator class
class Validator {
public:
    static bool validatePIN(const string& pin);
    static bool validateAmount(double amount);
    static bool validateAccountNumber(const string& accNum);
    static bool validateName(const string& name);
    static bool validatePhone(const string& phone);
    static bool validateEmail(const string& email);
};

// DateTime helper class
class DateTimeHelper {
public:
    static string getCurrentDateTime();
    static string formatDateTime(time_t timestamp);
    static string getDate(time_t timestamp);
    static string getTime(time_t timestamp);
    static time_t parseDateTime(const string& datetime);
    static bool isSameDay(time_t time1, time_t time2);
};

// Encryption helper (simple Caesar cipher for demonstration)
class Encryption {
public:
    static string encrypt(const string& data, int key = 3);
    static string decrypt(const string& data, int key = 3);
};

#endif
