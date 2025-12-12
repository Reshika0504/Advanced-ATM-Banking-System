#ifndef ATM_H
#define ATM_H

#include "Account.h"
#include <map>
#include <string>

using namespace std;

class ATM {
private:
    map<string, Account> accounts;
    Account* currentAccount;
    string accountsFile;
    int maxLoginAttempts;

    void loadAccounts();
    void saveAccounts();
    string generateAccountNumber();

public:
    ATM();
    ~ATM();

    // Account management
    bool createAccount(string name, string pin, double initialDeposit, AccountType type = AccountType::CHECKING);
    bool createAccountAdvanced(string name, string pin, string email, string phone, double initialDeposit, AccountType type);
    bool login(string accountNumber, string pin);
    void logout();
    
    // Banking operations
    void checkBalance();
    void depositMoney();
    void withdrawMoney();
    void transferMoney();
    void viewTransactionHistory();
    void viewAccountSummary();
    void generateAccountStatement();
    void changePIN();
    void applyInterest();
    void updateContactInfo();
    void setWithdrawalLimit();
    
    // Menu system
    void displayWelcomeScreen();
    void displayMainMenu();
    void displayAdvancedMenu();
    void run();
};

#endif
