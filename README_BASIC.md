# ATM Interface System

A comprehensive **ATM (Automated Teller Machine) Banking System** built in C++ with object-oriented programming principles. This console-based application simulates real-world banking operations with a user-friendly interface.

## 🌟 Features

### Account Management
- **Create New Account**: Register with name, 4-digit PIN, and initial deposit
- **Secure Login System**: Account number and PIN verification with attempt limits
- **Auto-generated Account Numbers**: Unique 10-digit account numbers

### Banking Operations
- **Check Balance**: View current account balance
- **Deposit Money**: Add funds to your account
- **Withdraw Money**: Withdraw cash with balance validation
- **Transaction History**: Complete record of all transactions with timestamps
- **Change PIN**: Update your security PIN

### Technical Features
- **Data Persistence**: Account data saved to file (accounts.dat)
- **Object-Oriented Design**: Modular classes (Account, ATM)
- **Input Validation**: Robust error handling
- **Security**: PIN-based authentication with attempt limits
- **Transaction Tracking**: Timestamp-based transaction history

## 📁 Project Structure

```
CPP Project/
│
├── Account.h           # Account class declaration
├── Account.cpp         # Account class implementation
├── ATM.h              # ATM class declaration
├── ATM.cpp            # ATM class implementation
├── main.cpp           # Main program entry point
├── build.bat          # Compilation script
├── README.md          # Project documentation
└── accounts.dat       # Data file (created at runtime)
```

## 🛠️ Technologies Used

- **Language**: C++11
- **Compiler**: G++ (MinGW)
- **Paradigm**: Object-Oriented Programming (OOP)
- **Data Structures**: 
  - STL Map for account storage
  - Vector for transaction history
  - String manipulation
  
## 📋 Class Design

### Account Class
```cpp
- Private Members: accountNumber, accountHolderName, pin, balance, transactionHistory
- Key Methods: deposit(), withdraw(), verifyPIN(), changePIN(), displayTransactionHistory()
```

### ATM Class
```cpp
- Private Members: accounts (map), currentAccount, accountsFile
- Key Methods: createAccount(), login(), logout(), banking operations
```

## 🚀 How to Compile

### Using the build script:
```bash
build.bat
```

### Manual compilation:
```bash
g++ -o ATM_System.exe main.cpp Account.cpp ATM.cpp -std=c++11
```

## 💻 How to Run

```bash
ATM_System.exe
```

## 📖 Usage Guide

### 1. First Time Users
1. Run the program
2. Select "Create New Account"
3. Enter your full name
4. Create a 4-digit PIN
5. Make an initial deposit
6. Save your generated account number

### 2. Existing Users
1. Select "Login to Existing Account"
2. Enter your account number
3. Enter your PIN
4. Access banking menu

### 3. Banking Menu Options
- **Option 1**: Check current balance
- **Option 2**: Deposit money
- **Option 3**: Withdraw money
- **Option 4**: View complete transaction history
- **Option 5**: Change your PIN
- **Option 6**: Logout

## 🔒 Security Features

- 4-digit PIN protection
- Maximum 3 login attempts
- PIN verification for sensitive operations
- Secure data storage

## 📊 Sample Output

```
************************************************************
                    WELCOME TO
               SECURE BANK ATM
************************************************************

1. Login to Existing Account
2. Create New Account
3. Exit

Enter your choice: 2

Enter your full name: John Doe
Create a 4-digit PIN: 1234
Enter initial deposit amount: $500

============================================================
ACCOUNT CREATED SUCCESSFULLY!
============================================================
Account Holder: John Doe
Account Number: 1234567890
Initial Deposit: $500.00
============================================================
```

## 🎯 Key Concepts Demonstrated

- **OOP Principles**: Encapsulation, Abstraction, Modularity
- **File I/O**: Reading/writing account data
- **Data Structures**: Maps, Vectors
- **Error Handling**: Input validation, boundary checks
- **Memory Management**: Dynamic memory handling
- **Standard Template Library (STL)**: Extensive use of STL containers
- **Time Management**: Transaction timestamps using ctime

## 🔮 Future Enhancements

- [ ] Multi-currency support
- [ ] Transfer between accounts
- [ ] Account statement generation (PDF)
- [ ] GUI implementation
- [ ] Database integration (SQLite)
- [ ] Email notifications
- [ ] Interest calculation
- [ ] Loan management system

## 📝 Resume Highlights

This project demonstrates:
- Strong **C++ programming skills**
- **Object-Oriented Design** expertise
- **File handling** and data persistence
- **Problem-solving** abilities
- Understanding of **banking domain logic**
- Clean, **maintainable code** structure
- **User experience** consideration

## 🤝 Contributing

This is a portfolio project. Suggestions and improvements are welcome!

## 📄 License

This project is free to use for educational and portfolio purposes.

## 👨‍💻 Author

Created as a professional portfolio project to demonstrate C++ programming capabilities.

---

**Note**: This is a simulation project for educational purposes. Not intended for production banking use.
