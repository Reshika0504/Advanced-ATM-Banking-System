#include "Utils.h"
#include <iostream>
#include <ctime>
#include <algorithm>

using namespace std;

// Logger implementation
string Logger::logFile = "atm_log.txt";

void Logger::log(const string& message, const string& level) {
    ofstream file(logFile, ios::app);
    if (file.is_open()) {
        file << "[" << DateTimeHelper::getCurrentDateTime() << "] "
             << "[" << level << "] " << message << endl;
        file.close();
    }
}

void Logger::logTransaction(const string& accountNum, const string& transaction) {
    string maskedAccount = accountNum.substr(0, 2) + "****" + accountNum.substr(6);
    log("Account: " + maskedAccount + " - " + transaction, "TRANSACTION");
}

void Logger::setLogFile(const string& filename) {
    logFile = filename;
}

// Validator implementation
bool Validator::validatePIN(const string& pin) {
    if (pin.length() != 4) return false;
    
    for (char c : pin) {
        if (!isdigit(c)) return false;
    }
    return true;
}

bool Validator::validateAmount(double amount) {
    return amount > 0 && amount <= 1000000; // Max $1M per transaction
}

bool Validator::validateAccountNumber(const string& accNum) {
    if (accNum.length() != 10) return false;
    
    for (char c : accNum) {
        if (!isdigit(c)) return false;
    }
    return true;
}

bool Validator::validateName(const string& name) {
    if (name.length() < 2 || name.length() > 50) return false;
    
    for (char c : name) {
        if (!isalpha(c) && c != ' ' && c != '.' && c != '-') return false;
    }
    return true;
}

bool Validator::validatePhone(const string& phone) {
    regex phoneRegex("^[0-9]{10}$");
    return regex_match(phone, phoneRegex);
}

bool Validator::validateEmail(const string& email) {
    regex emailRegex("^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\\.[a-zA-Z]{2,}$");
    return regex_match(email, emailRegex);
}

// DateTimeHelper implementation
string DateTimeHelper::getCurrentDateTime() {
    time_t now = time(0);
    return formatDateTime(now);
}

string DateTimeHelper::formatDateTime(time_t timestamp) {
    char buffer[80];
    struct tm* timeinfo = localtime(&timestamp);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", timeinfo);
    return string(buffer);
}

string DateTimeHelper::getDate(time_t timestamp) {
    char buffer[80];
    struct tm* timeinfo = localtime(&timestamp);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", timeinfo);
    return string(buffer);
}

string DateTimeHelper::getTime(time_t timestamp) {
    char buffer[80];
    struct tm* timeinfo = localtime(&timestamp);
    strftime(buffer, sizeof(buffer), "%H:%M:%S", timeinfo);
    return string(buffer);
}

time_t DateTimeHelper::parseDateTime(const string& datetime) {
    // Simple implementation - returns current time
    return time(0);
}

bool DateTimeHelper::isSameDay(time_t time1, time_t time2) {
    return getDate(time1) == getDate(time2);
}

// Encryption implementation (Caesar cipher)
string Encryption::encrypt(const string& data, int key) {
    string result = data;
    for (char& c : result) {
        if (isalnum(c)) {
            if (isdigit(c)) {
                c = ((c - '0' + key) % 10) + '0';
            } else if (isupper(c)) {
                c = ((c - 'A' + key) % 26) + 'A';
            } else {
                c = ((c - 'a' + key) % 26) + 'a';
            }
        }
    }
    return result;
}

string Encryption::decrypt(const string& data, int key) {
    return encrypt(data, -key + 26); // Reverse encryption
}
