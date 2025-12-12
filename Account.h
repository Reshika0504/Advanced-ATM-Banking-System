#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <vector>
#include <ctime>
#include "Utils.h"

using namespace std;

// Enhanced structure to store transaction details
struct Transaction {
    string type;
    TransactionType transType;
    double amount;
    double balanceAfter;
    time_t timestamp;
    string description;
    string referenceNumber;
};

class Account {
private:
    string accountNumber;
    string accountHolderName;
    string pin;
    string email;
    string phone;
    double balance;
    AccountType accountType;
    double interestRate;
    double dailyWithdrawalLimit;
    double totalWithdrawnToday;
    time_t lastWithdrawalDate;
    vector<Transaction> transactionHistory;
    int transactionCount;

public:
    // Constructors
    Account();
    Account(string accNum, string name, string pinCode, double initialBalance = 0.0, 
            AccountType type = AccountType::CHECKING);
    Account(string accNum, string name, string pinCode, string emailAddr, 
            string phoneNum, double initialBalance, AccountType type);

    // Getters
    string getAccountNumber() const;
    string getAccountHolderName() const;
    double getBalance() const;
    AccountType getAccountType() const;
    string getAccountTypeString() const;
    double getInterestRate() const;
    double getDailyWithdrawalLimit() const;
    double getRemainingDailyLimit() const;
    string getEmail() const;
    string getPhone() const;
    int getTransactionCount() const;
    vector<Transaction> getTransactionHistory() const;

    // Account operations
    bool verifyPIN(const string& inputPIN) const;
    bool changePIN(const string& oldPIN, const string& newPIN);
    bool deposit(double amount, const string& description = "Cash Deposit");
    bool withdraw(double amount, const string& description = "Cash Withdrawal");
    bool transfer(double amount, Account& toAccount);
    void addTransaction(string type, TransactionType transType, double amount, const string& desc = "");
    void displayTransactionHistory() const;
    void displayAccountSummary() const;
    
    // Advanced features
    void calculateInterest();
    void applyMonthlyFee();
    bool checkDailyLimit(double amount);
    void resetDailyLimit();
    void generateStatement(const string& startDate, const string& endDate) const;
    
    // Setters
    void setEmail(const string& emailAddr);
    void setPhone(const string& phoneNum);
    void setDailyWithdrawalLimit(double limit);

    // Data persistence
    string serializeAccount() const;
    static Account deserializeAccount(const string& data);
    
    // Utility methods
    string generateReferenceNumber() const;
};

#endif
