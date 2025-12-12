#include "ATM.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

// Constructor
ATM::ATM() : currentAccount(nullptr), accountsFile("accounts.dat"), maxLoginAttempts(3) {
    srand(time(0));
    loadAccounts();
}

// Destructor
ATM::~ATM() {
    saveAccounts();
}

// Load accounts from file
void ATM::loadAccounts() {
    ifstream file(accountsFile);
    if (!file.is_open()) {
        return; // File doesn't exist yet
    }

    string line;
    while (getline(file, line)) {
        if (!line.empty()) {
            Account acc = Account::deserializeAccount(line);
            accounts[acc.getAccountNumber()] = acc;
        }
    }
    file.close();
}

// Save accounts to file
void ATM::saveAccounts() {
    ofstream file(accountsFile);
    if (!file.is_open()) {
        cout << "Error saving accounts!" << endl;
        return;
    }

    for (const auto& pair : accounts) {
        file << pair.second.serializeAccount() << endl;
    }
    file.close();
}

// Generate random account number
string ATM::generateAccountNumber() {
    string accNum = "";
    for (int i = 0; i < 10; i++) {
        accNum += to_string(rand() % 10);
    }
    return accNum;
}

// Create new account
bool ATM::createAccount(string name, string pin, double initialDeposit, AccountType type) {
    if (!Validator::validateName(name)) {
        cout << "Invalid name! Must be 2-50 characters, letters only." << endl;
        return false;
    }
    
    if (!Validator::validatePIN(pin)) {
        cout << "Invalid PIN! PIN must be exactly 4 digits." << endl;
        return false;
    }

    if (initialDeposit < 0) {
        cout << "Initial deposit cannot be negative!" << endl;
        return false;
    }

    string accountNumber = generateAccountNumber();
    while (accounts.find(accountNumber) != accounts.end()) {
        accountNumber = generateAccountNumber();
    }

    Account newAccount(accountNumber, name, pin, initialDeposit, type);
    accounts[accountNumber] = newAccount;
    saveAccounts();

    cout << "\n" << string(60, '=') << endl;
    cout << "ACCOUNT CREATED SUCCESSFULLY!" << endl;
    cout << string(60, '=') << endl;
    cout << "Account Holder: " << name << endl;
    cout << "Account Type: " << newAccount.getAccountTypeString() << endl;
    cout << "Account Number: " << accountNumber << endl;
    cout << "Initial Deposit: $" << fixed << setprecision(2) << initialDeposit << endl;
    cout << "Interest Rate: " << fixed << setprecision(2) << (newAccount.getInterestRate() * 100) << "%" << endl;
    cout << string(60, '=') << endl;
    cout << "\nPlease save your account number for future login!" << endl;

    return true;
}

// Create account with full contact info
bool ATM::createAccountAdvanced(string name, string pin, string email, string phone, double initialDeposit, AccountType type) {
    if (!Validator::validateName(name) || !Validator::validatePIN(pin)) {
        cout << "Invalid name or PIN!" << endl;
        return false;
    }
    
    if (!Validator::validateEmail(email)) {
        cout << "Invalid email format!" << endl;
        return false;
    }
    
    if (!Validator::validatePhone(phone)) {
        cout << "Invalid phone number! Must be 10 digits." << endl;
        return false;
    }

    string accountNumber = generateAccountNumber();
    while (accounts.find(accountNumber) != accounts.end()) {
        accountNumber = generateAccountNumber();
    }

    Account newAccount(accountNumber, name, pin, email, phone, initialDeposit, type);
    accounts[accountNumber] = newAccount;
    saveAccounts();

    cout << "\n" << string(60, '=') << endl;
    cout << "ACCOUNT CREATED SUCCESSFULLY!" << endl;
    cout << string(60, '=') << endl;
    cout << "Account Holder: " << name << endl;
    cout << "Account Type: " << newAccount.getAccountTypeString() << endl;
    cout << "Account Number: " << accountNumber << endl;
    cout << "Email: " << email << endl;
    cout << "Phone: " << phone << endl;
    cout << "Initial Deposit: $" << fixed << setprecision(2) << initialDeposit << endl;
    cout << string(60, '=') << endl;

    return true;
}

// Login to account
bool ATM::login(string accountNumber, string pin) {
    auto it = accounts.find(accountNumber);
    if (it == accounts.end()) {
        cout << "Account not found!" << endl;
        return false;
    }

    int attempts = 0;
    while (attempts < maxLoginAttempts) {
        if (it->second.verifyPIN(pin)) {
            currentAccount = &it->second;
            cout << "\nLogin successful! Welcome, " << currentAccount->getAccountHolderName() << "!" << endl;
            return true;
        }
        
        attempts++;
        if (attempts < maxLoginAttempts) {
            cout << "Incorrect PIN! Attempts remaining: " << (maxLoginAttempts - attempts) << endl;
            cout << "Enter PIN: ";
            cin >> pin;
        }
    }

    cout << "Maximum login attempts exceeded. Access denied." << endl;
    return false;
}

// Logout
void ATM::logout() {
    if (currentAccount) {
        saveAccounts();
        cout << "\nThank you for banking with us, " << currentAccount->getAccountHolderName() << "!" << endl;
        currentAccount = nullptr;
    }
}

// Check balance
void ATM::checkBalance() {
    if (!currentAccount) {
        cout << "Please login first!" << endl;
        return;
    }

    cout << "\n" << string(60, '=') << endl;
    cout << "ACCOUNT BALANCE" << endl;
    cout << string(60, '=') << endl;
    cout << "Account Holder: " << currentAccount->getAccountHolderName() << endl;
    cout << "Account Number: " << currentAccount->getAccountNumber() << endl;
    cout << "Current Balance: $" << fixed << setprecision(2) << currentAccount->getBalance() << endl;
    cout << string(60, '=') << endl;
}

// Deposit money
void ATM::depositMoney() {
    if (!currentAccount) {
        cout << "Please login first!" << endl;
        return;
    }

    double amount;
    cout << "\nEnter amount to deposit: $";
    cin >> amount;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input!" << endl;
        return;
    }

    if (currentAccount->deposit(amount)) {
        saveAccounts();
        cout << "\n" << string(60, '=') << endl;
        cout << "DEPOSIT SUCCESSFUL!" << endl;
        cout << string(60, '=') << endl;
        cout << "Amount Deposited: $" << fixed << setprecision(2) << amount << endl;
        cout << "New Balance: $" << fixed << setprecision(2) << currentAccount->getBalance() << endl;
        cout << string(60, '=') << endl;
    }
}

// Withdraw money
void ATM::withdrawMoney() {
    if (!currentAccount) {
        cout << "Please login first!" << endl;
        return;
    }

    double amount;
    cout << "\nEnter amount to withdraw: $";
    cin >> amount;

    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input!" << endl;
        return;
    }

    if (currentAccount->withdraw(amount)) {
        saveAccounts();
        cout << "\n" << string(60, '=') << endl;
        cout << "WITHDRAWAL SUCCESSFUL!" << endl;
        cout << string(60, '=') << endl;
        cout << "Amount Withdrawn: $" << fixed << setprecision(2) << amount << endl;
        cout << "New Balance: $" << fixed << setprecision(2) << currentAccount->getBalance() << endl;
        cout << string(60, '=') << endl;
        cout << "\nPlease collect your cash." << endl;
    }
}

// View transaction history
void ATM::viewTransactionHistory() {
    if (!currentAccount) {
        cout << "Please login first!" << endl;
        return;
    }

    currentAccount->displayTransactionHistory();
}

// Change PIN
void ATM::changePIN() {
    if (!currentAccount) {
        cout << "Please login first!" << endl;
        return;
    }

    string oldPIN, newPIN, confirmPIN;
    
    cout << "\nEnter current PIN: ";
    cin >> oldPIN;
    
    cout << "Enter new PIN (4 digits): ";
    cin >> newPIN;
    
    if (!Validator::validatePIN(newPIN)) {
        cout << "PIN must be exactly 4 digits!" << endl;
        return;
    }
    
    cout << "Confirm new PIN: ";
    cin >> confirmPIN;
    
    if (newPIN != confirmPIN) {
        cout << "PINs do not match!" << endl;
        return;
    }

    if (currentAccount->changePIN(oldPIN, newPIN)) {
        saveAccounts();
        cout << "\nPIN changed successfully!" << endl;
    } else {
        cout << "\nIncorrect current PIN!" << endl;
    }
}

// NEW ADVANCED FEATURES

// Transfer money
void ATM::transferMoney() {
    if (!currentAccount) {
        cout << "Please login first!" << endl;
        return;
    }

    string toAccountNumber;
    double amount;
    
    cout << "\nEnter destination account number: ";
    cin >> toAccountNumber;
    
    if (!Validator::validateAccountNumber(toAccountNumber)) {
        cout << "Invalid account number format!" << endl;
        return;
    }
    
    auto it = accounts.find(toAccountNumber);
    if (it == accounts.end()) {
        cout << "Destination account not found!" << endl;
        return;
    }
    
    if (toAccountNumber == currentAccount->getAccountNumber()) {
        cout << "Cannot transfer to the same account!" << endl;
        return;
    }
    
    cout << "Transfer to: " << it->second.getAccountHolderName() << endl;
    cout << "Enter amount to transfer: $";
    cin >> amount;
    
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input!" << endl;
        return;
    }
    
    if (currentAccount->transfer(amount, it->second)) {
        saveAccounts();
        cout << "\n" << string(60, '=') << endl;
        cout << "TRANSFER SUCCESSFUL!" << endl;
        cout << string(60, '=') << endl;
        cout << "Amount Transferred: $" << fixed << setprecision(2) << amount << endl;
        cout << "To: " << it->second.getAccountHolderName() << " (" << toAccountNumber << ")" << endl;
        cout << "New Balance: $" << fixed << setprecision(2) << currentAccount->getBalance() << endl;
        cout << string(60, '=') << endl;
    }
}

// View account summary
void ATM::viewAccountSummary() {
    if (!currentAccount) {
        cout << "Please login first!" << endl;
        return;
    }
    currentAccount->displayAccountSummary();
}

// Generate account statement
void ATM::generateAccountStatement() {
    if (!currentAccount) {
        cout << "Please login first!" << endl;
        return;
    }
    
    string startDate = DateTimeHelper::getDate(time(0) - (30 * 24 * 60 * 60)); // 30 days ago
    string endDate = DateTimeHelper::getDate(time(0));
    
    currentAccount->generateStatement(startDate, endDate);
    
    // Also save to file
    string filename = "statement_" + currentAccount->getAccountNumber() + ".txt";
    cout << "\nStatement saved to: " << filename << endl;
}

// Apply interest to account
void ATM::applyInterest() {
    if (!currentAccount) {
        cout << "Please login first!" << endl;
        return;
    }
    
    currentAccount->calculateInterest();
    saveAccounts();
}

// Update contact information
void ATM::updateContactInfo() {
    if (!currentAccount) {
        cout << "Please login first!" << endl;
        return;
    }
    
    int choice;
    cout << "\n1. Update Email" << endl;
    cout << "2. Update Phone" << endl;
    cout << "Enter choice: ";
    cin >> choice;
    
    cin.ignore();
    
    if (choice == 1) {
        string email;
        cout << "Enter new email: ";
        getline(cin, email);
        currentAccount->setEmail(email);
        saveAccounts();
    } else if (choice == 2) {
        string phone;
        cout << "Enter new phone (10 digits): ";
        getline(cin, phone);
        currentAccount->setPhone(phone);
        saveAccounts();
    } else {
        cout << "Invalid choice!" << endl;
    }
}

// Set withdrawal limit
void ATM::setWithdrawalLimit() {
    if (!currentAccount) {
        cout << "Please login first!" << endl;
        return;
    }
    
    double limit;
    cout << "\nCurrent daily withdrawal limit: $" << fixed << setprecision(2) 
         << currentAccount->getDailyWithdrawalLimit() << endl;
    cout << "Enter new daily withdrawal limit ($1 - $50,000): $";
    cin >> limit;
    
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input!" << endl;
        return;
    }
    
    currentAccount->setDailyWithdrawalLimit(limit);
    saveAccounts();
}

// Display welcome screen
void ATM::displayWelcomeScreen() {
    system("cls");
    cout << "\n" << string(60, '*') << endl;
    cout << string(20, ' ') << "WELCOME TO" << endl;
    cout << string(15, ' ') << "SECURE BANK ATM" << endl;
    cout << string(60, '*') << endl;
}

// Display main menu
void ATM::displayMainMenu() {
    cout << "\n" << string(70, '-') << endl;
    cout << "MAIN MENU" << endl;
    cout << string(70, '-') << endl;
    cout << "1. Check Balance" << endl;
    cout << "2. Deposit Money" << endl;
    cout << "3. Withdraw Money" << endl;
    cout << "4. Transfer Money" << endl;
    cout << "5. View Transaction History" << endl;
    cout << "6. View Account Summary" << endl;
    cout << "7. Generate Account Statement" << endl;
    cout << "8. Advanced Options" << endl;
    cout << "9. Logout" << endl;
    cout << string(70, '-') << endl;
    cout << "Enter your choice: ";
}

// Display advanced menu
void ATM::displayAdvancedMenu() {
    cout << "\n" << string(70, '-') << endl;
    cout << "ADVANCED OPTIONS" << endl;
    cout << string(70, '-') << endl;
    cout << "1. Change PIN" << endl;
    cout << "2. Apply Interest (Savings Account)" << endl;
    cout << "3. Update Contact Information" << endl;
    cout << "4. Set Daily Withdrawal Limit" << endl;
    cout << "5. Back to Main Menu" << endl;
    cout << string(70, '-') << endl;
    cout << "Enter your choice: ";
}

// Run ATM system
void ATM::run() {
    while (true) {
        displayWelcomeScreen();
        
        cout << "\n1. Login to Existing Account" << endl;
        cout << "2. Create New Account" << endl;
        cout << "3. Exit" << endl;
        cout << "\nEnter your choice: ";
        
        int choice;
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please try again." << endl;
            system("pause");
            continue;
        }

        if (choice == 1) {
            // Login
            string accountNumber, pin;
            cout << "\nEnter Account Number: ";
            cin >> accountNumber;
            cout << "Enter PIN: ";
            cin >> pin;

            if (login(accountNumber, pin)) {
                // Main banking menu
                while (currentAccount) {
                    displayMainMenu();
                    
                    int menuChoice;
                    cin >> menuChoice;

                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cout << "Invalid input!" << endl;
                        system("pause");
                        continue;
                    }

                    switch (menuChoice) {
                        case 1:
                            checkBalance();
                            break;
                        case 2:
                            depositMoney();
                            break;
                        case 3:
                            withdrawMoney();
                            break;
                        case 4:
                            transferMoney();
                            break;
                        case 5:
                            viewTransactionHistory();
                            break;
                        case 6:
                            viewAccountSummary();
                            break;
                        case 7:
                            generateAccountStatement();
                            break;
                        case 8:
                            // Advanced menu
                            {
                                int advChoice;
                                displayAdvancedMenu();
                                cin >> advChoice;
                                
                                switch (advChoice) {
                                    case 1:
                                        changePIN();
                                        break;
                                    case 2:
                                        applyInterest();
                                        break;
                                    case 3:
                                        updateContactInfo();
                                        break;
                                    case 4:
                                        setWithdrawalLimit();
                                        break;
                                    case 5:
                                        break; // Back to main menu
                                    default:
                                        cout << "Invalid choice!" << endl;
                                }
                            }
                            break;
                        case 9:
                            logout();
                            break;
                        default:
                            cout << "Invalid choice!" << endl;
                    }

                    if (currentAccount) {
                        system("pause");
                    }
                }
            } else {
                system("pause");
            }
        }
        else if (choice == 2) {
            // Create account
            string name, pin;
            double initialDeposit;
            int accType;

            cin.ignore();
            cout << "\nEnter your full name: ";
            getline(cin, name);
            
            cout << "Select account type:\n";
            cout << "1. Checking Account (0.1% interest)\n";
            cout << "2. Savings Account (3.5% interest)\n";
            cout << "Choice: ";
            cin >> accType;
            
            AccountType type = (accType == 2) ? AccountType::SAVINGS : AccountType::CHECKING;
            
            cout << "Create a 4-digit PIN: ";
            cin >> pin;
            
            cout << "Enter initial deposit amount: $";
            cin >> initialDeposit;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input!" << endl;
            } else {
                createAccount(name, pin, initialDeposit, type);
            }
            system("pause");
        }
        else if (choice == 3) {
            // Exit
            cout << "\nThank you for using Secure Bank ATM!" << endl;
            cout << "Have a great day!" << endl;
            break;
        }
        else {
            cout << "Invalid choice! Please try again." << endl;
            system("pause");
        }
    }
}
