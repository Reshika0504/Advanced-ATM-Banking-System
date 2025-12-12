#include "Account.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <ctime>

using namespace std;

// Default constructor
Account::Account() : accountNumber(""), accountHolderName(""), pin(""), email(""), 
                     phone(""), balance(0.0), accountType(AccountType::CHECKING),
                     interestRate(0.0), dailyWithdrawalLimit(5000.0), 
                     totalWithdrawnToday(0.0), lastWithdrawalDate(0), transactionCount(0) {}

// Basic constructor
Account::Account(string accNum, string name, string pinCode, double initialBalance, AccountType type)
    : accountNumber(accNum), accountHolderName(name), pin(pinCode), email(""),
      phone(""), balance(initialBalance), accountType(type),
      dailyWithdrawalLimit(5000.0), totalWithdrawnToday(0.0), 
      lastWithdrawalDate(0), transactionCount(0) {
    
    // Set interest rate based on account type
    if (accountType == AccountType::SAVINGS) {
        interestRate = 0.035; // 3.5% for savings
    } else {
        interestRate = 0.001; // 0.1% for checking
    }
    
    if (initialBalance > 0) {
        addTransaction("Initial Deposit", TransactionType::DEPOSIT, initialBalance, "Account Opening");
    }
    
    Logger::log("Account created: " + accountNumber + " - " + name, "INFO");
}

// Full constructor with contact info
Account::Account(string accNum, string name, string pinCode, string emailAddr, 
                 string phoneNum, double initialBalance, AccountType type)
    : accountNumber(accNum), accountHolderName(name), pin(pinCode), 
      email(emailAddr), phone(phoneNum), balance(initialBalance), 
      accountType(type), dailyWithdrawalLimit(5000.0), 
      totalWithdrawnToday(0.0), lastWithdrawalDate(0), transactionCount(0) {
    
    if (accountType == AccountType::SAVINGS) {
        interestRate = 0.035;
    } else {
        interestRate = 0.001;
    }
    
    if (initialBalance > 0) {
        addTransaction("Initial Deposit", TransactionType::DEPOSIT, initialBalance, "Account Opening");
    }
    
    Logger::log("Account created: " + accountNumber + " - " + name, "INFO");
}

// Getters
string Account::getAccountNumber() const {
    return accountNumber;
}

string Account::getAccountHolderName() const {
    return accountHolderName;
}

double Account::getBalance() const {
    return balance;
}

AccountType Account::getAccountType() const {
    return accountType;
}

string Account::getAccountTypeString() const {
    return (accountType == AccountType::SAVINGS) ? "Savings" : "Checking";
}

double Account::getInterestRate() const {
    return interestRate;
}

double Account::getDailyWithdrawalLimit() const {
    return dailyWithdrawalLimit;
}

double Account::getRemainingDailyLimit() const {
    time_t now = time(0);
    if (!DateTimeHelper::isSameDay(lastWithdrawalDate, now)) {
        return dailyWithdrawalLimit;
    }
    return dailyWithdrawalLimit - totalWithdrawnToday;
}

string Account::getEmail() const {
    return email;
}

string Account::getPhone() const {
    return phone;
}

int Account::getTransactionCount() const {
    return transactionCount;
}

vector<Transaction> Account::getTransactionHistory() const {
    return transactionHistory;
}

// Verify PIN
bool Account::verifyPIN(const string& inputPIN) const {
    return pin == inputPIN;
}

// Change PIN
bool Account::changePIN(const string& oldPIN, const string& newPIN) {
    if (verifyPIN(oldPIN)) {
        pin = newPIN;
        return true;
    }
    return false;
}

// Deposit money
bool Account::deposit(double amount, const string& description) {
    if (!Validator::validateAmount(amount)) {
        cout << "Invalid deposit amount! Must be between $0 and $1,000,000." << endl;
        return false;
    }
    balance += amount;
    addTransaction("Deposit", TransactionType::DEPOSIT, amount, description);
    Logger::logTransaction(accountNumber, "Deposit: $" + to_string(amount));
    return true;
}

// Withdraw money
bool Account::withdraw(double amount, const string& description) {
    if (!Validator::validateAmount(amount)) {
        cout << "Invalid withdrawal amount!" << endl;
        return false;
    }
    if (amount > balance) {
        cout << "Insufficient balance!" << endl;
        Logger::logTransaction(accountNumber, "Failed withdrawal attempt: $" + to_string(amount) + " - Insufficient funds");
        return false;
    }
    
    // Check daily withdrawal limit
    if (!checkDailyLimit(amount)) {
        cout << "Daily withdrawal limit exceeded!" << endl;
        cout << "Remaining daily limit: $" << fixed << setprecision(2) << getRemainingDailyLimit() << endl;
        Logger::logTransaction(accountNumber, "Failed withdrawal: Daily limit exceeded");
        return false;
    }
    
    balance -= amount;
    totalWithdrawnToday += amount;
    lastWithdrawalDate = time(0);
    addTransaction("Withdrawal", TransactionType::WITHDRAWAL, amount, description);
    Logger::logTransaction(accountNumber, "Withdrawal: $" + to_string(amount));
    return true;
}

// Transfer money to another account
bool Account::transfer(double amount, Account& toAccount) {
    if (amount <= 0) {
        cout << "Invalid transfer amount!" << endl;
        return false;
    }
    
    if (amount > balance) {
        cout << "Insufficient balance for transfer!" << endl;
        return false;
    }
    
    // Deduct from this account
    balance -= amount;
    string desc = "Transfer to " + toAccount.getAccountNumber();
    addTransaction("Transfer Out", TransactionType::TRANSFER_OUT, amount, desc);
    
    // Add to destination account
    toAccount.balance += amount;
    string desc2 = "Transfer from " + accountNumber;
    toAccount.addTransaction("Transfer In", TransactionType::TRANSFER_IN, amount, desc2);
    
    Logger::logTransaction(accountNumber, "Transfer: $" + to_string(amount) + " to " + toAccount.getAccountNumber());
    Logger::logTransaction(toAccount.getAccountNumber(), "Received transfer: $" + to_string(amount) + " from " + accountNumber);
    
    cout << "\nTransfer successful!" << endl;
    return true;
}

// Add transaction to history
void Account::addTransaction(string type, TransactionType transType, double amount, const string& desc) {
    Transaction trans;
    trans.type = type;
    trans.transType = transType;
    trans.amount = amount;
    trans.balanceAfter = balance;
    trans.timestamp = time(0);
    trans.description = desc.empty() ? type : desc;
    trans.referenceNumber = generateReferenceNumber();
    transactionHistory.push_back(trans);
    transactionCount++;
}

// Display transaction history
void Account::displayTransactionHistory() const {
    if (transactionHistory.empty()) {
        cout << "\nNo transactions found." << endl;
        return;
    }

    cout << "\n" << string(80, '=') << endl;
    cout << "TRANSACTION HISTORY" << endl;
    cout << string(80, '=') << endl;
    cout << left << setw(20) << "Date & Time" 
         << setw(20) << "Type" 
         << setw(15) << "Amount" 
         << setw(15) << "Balance" << endl;
    cout << string(80, '-') << endl;

    for (const auto& trans : transactionHistory) {
        char* dt = ctime(&trans.timestamp);
        string dateTime(dt);
        dateTime = dateTime.substr(0, dateTime.length() - 1); // Remove newline

        cout << left << setw(20) << dateTime.substr(4, 12)
             << setw(20) << trans.type
             << "$" << setw(14) << fixed << setprecision(2) << trans.amount
             << "$" << setw(14) << fixed << setprecision(2) << trans.balanceAfter << endl;
    }
    cout << string(80, '=') << endl;
}

// Serialize account data for file storage
string Account::serializeAccount() const {
    stringstream ss;
    ss << accountNumber << "|" << accountHolderName << "|" << pin << "|" << balance;
    return ss.str();
}

// Deserialize account data from file
Account Account::deserializeAccount(const string& data) {
    stringstream ss(data);
    string accNum, name, pinCode, balStr;
    
    getline(ss, accNum, '|');
    getline(ss, name, '|');
    getline(ss, pinCode, '|');
    getline(ss, balStr, '|');
    
    double bal = stod(balStr);
    return Account(accNum, name, pinCode, bal);
}

// Advanced features implementations

// Display account summary
void Account::displayAccountSummary() const {
    cout << "\n" << string(80, '=') << endl;
    cout << "ACCOUNT SUMMARY" << endl;
    cout << string(80, '=') << endl;
    cout << "Account Number: " << accountNumber << endl;
    cout << "Account Holder: " << accountHolderName << endl;
    cout << "Account Type: " << getAccountTypeString() << endl;
    cout << "Current Balance: $" << fixed << setprecision(2) << balance << endl;
    cout << "Interest Rate: " << fixed << setprecision(2) << (interestRate * 100) << "%" << endl;
    cout << "Daily Withdrawal Limit: $" << fixed << setprecision(2) << dailyWithdrawalLimit << endl;
    cout << "Remaining Daily Limit: $" << fixed << setprecision(2) << getRemainingDailyLimit() << endl;
    cout << "Total Transactions: " << transactionCount << endl;
    if (!email.empty()) cout << "Email: " << email << endl;
    if (!phone.empty()) cout << "Phone: " << phone << endl;
    cout << string(80, '=') << endl;
}

// Calculate and credit interest
void Account::calculateInterest() {
    double interest = balance * (interestRate / 12.0); // Monthly interest
    if (interest > 0) {
        balance += interest;
        addTransaction("Interest Credit", TransactionType::INTEREST_CREDIT, interest, 
                      "Monthly interest @ " + to_string(interestRate * 100) + "%");
        Logger::log("Interest credited to account " + accountNumber + ": $" + to_string(interest), "INFO");
        cout << "\nInterest credited: $" << fixed << setprecision(2) << interest << endl;
    }
}

// Apply monthly maintenance fee (for checking accounts)
void Account::applyMonthlyFee() {
    if (accountType == AccountType::CHECKING && balance < 1000.0) {
        double fee = 10.0;
        if (balance >= fee) {
            balance -= fee;
            addTransaction("Monthly Fee", TransactionType::FEE_DEBIT, fee, "Maintenance fee");
            Logger::log("Monthly fee applied to account " + accountNumber + ": $" + to_string(fee), "INFO");
            cout << "\nMonthly maintenance fee applied: $" << fixed << setprecision(2) << fee << endl;
        }
    }
}

// Check if withdrawal is within daily limit
bool Account::checkDailyLimit(double amount) {
    time_t now = time(0);
    
    // Reset if it's a new day
    if (!DateTimeHelper::isSameDay(lastWithdrawalDate, now)) {
        totalWithdrawnToday = 0;
    }
    
    return (totalWithdrawnToday + amount) <= dailyWithdrawalLimit;
}

// Reset daily withdrawal limit
void Account::resetDailyLimit() {
    totalWithdrawnToday = 0;
    lastWithdrawalDate = time(0);
}

// Generate account statement
void Account::generateStatement(const string& startDate, const string& endDate) const {
    cout << "\n" << string(90, '=') << endl;
    cout << "ACCOUNT STATEMENT" << endl;
    cout << "Account: " << accountNumber << " | " << accountHolderName << endl;
    cout << "Statement Period: " << startDate << " to " << endDate << endl;
    cout << string(90, '=') << endl;
    
    cout << left << setw(20) << "Date/Time" 
         << setw(20) << "Type" 
         << setw(25) << "Description"
         << setw(12) << "Amount" 
         << setw(13) << "Balance" << endl;
    cout << string(90, '-') << endl;
    
    double totalDeposits = 0, totalWithdrawals = 0;
    int count = 0;
    
    for (const auto& trans : transactionHistory) {
        string datetime = DateTimeHelper::formatDateTime(trans.timestamp);
        
        cout << left << setw(20) << datetime.substr(0, 19)
             << setw(20) << trans.type
             << setw(25) << trans.description.substr(0, 24)
             << "$" << setw(11) << fixed << setprecision(2) << trans.amount
             << "$" << setw(12) << fixed << setprecision(2) << trans.balanceAfter << endl;
        
        if (trans.transType == TransactionType::DEPOSIT || trans.transType == TransactionType::TRANSFER_IN) {
            totalDeposits += trans.amount;
        } else if (trans.transType == TransactionType::WITHDRAWAL || trans.transType == TransactionType::TRANSFER_OUT) {
            totalWithdrawals += trans.amount;
        }
        count++;
    }
    
    cout << string(90, '=') << endl;
    cout << "Total Transactions: " << count << endl;
    cout << "Total Deposits: $" << fixed << setprecision(2) << totalDeposits << endl;
    cout << "Total Withdrawals: $" << fixed << setprecision(2) << totalWithdrawals << endl;
    cout << "Current Balance: $" << fixed << setprecision(2) << balance << endl;
    cout << string(90, '=') << endl;
}

// Setters
void Account::setEmail(const string& emailAddr) {
    if (Validator::validateEmail(emailAddr)) {
        email = emailAddr;
        Logger::log("Email updated for account " + accountNumber, "INFO");
    } else {
        cout << "Invalid email format!" << endl;
    }
}

void Account::setPhone(const string& phoneNum) {
    if (Validator::validatePhone(phoneNum)) {
        phone = phoneNum;
        Logger::log("Phone updated for account " + accountNumber, "INFO");
    } else {
        cout << "Invalid phone format! Must be 10 digits." << endl;
    }
}

void Account::setDailyWithdrawalLimit(double limit) {
    if (limit > 0 && limit <= 50000) {
        dailyWithdrawalLimit = limit;
        Logger::log("Daily withdrawal limit updated for account " + accountNumber + ": $" + to_string(limit), "INFO");
    } else {
        cout << "Invalid limit! Must be between $1 and $50,000." << endl;
    }
}

// Generate unique reference number for transactions
string Account::generateReferenceNumber() const {
    time_t now = time(0);
    stringstream ss;
    ss << "TXN" << now << transactionCount;
    return ss.str();
}
