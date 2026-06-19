/*
 * Bank.cpp
 * Purpose: Implements Bank operations and account management logic
 */

#include "Bank.h"
#include <iostream>
#include <cstring>
using namespace std;

// Constructor
Bank::Bank() {
    accountCount = 0;
    nextAccountNumber = 1001;
}

// Find account index in array
int Bank::findAccountIndex(int accNum) const {
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].getAccountNumber() == accNum) {
            return i;
        }
    }
    return -1; // Not found
}

// Create account with initial deposit
void Bank::createAccount(const char* name, int pin, double initialDeposit) {
    if (accountCount >= MAX_ACCOUNTS) {
        cout << "\nError: Bank capacity reached. Cannot create more accounts." << endl;
        return;
    }
    
    if (initialDeposit < 500) {
        cout << "\nError: Minimum initial deposit is Rs. 500" << endl;
        return;
    }
    
    accounts[accountCount] = Account(nextAccountNumber, name, pin, initialDeposit);
    cout << "\nAccount created successfully!" << endl;
    cout << "Your Account Number: " << nextAccountNumber << endl;
    
    accountCount++;
    nextAccountNumber++;
}

// Overloaded: Create account with default deposit of 500
void Bank::createAccount(const char* name, int pin) {
    createAccount(name, pin, 500.0);
}

bool Bank::accountExists(int accNum) {
    // Reuse our private helper to check existence
    if (findAccountIndex(accNum) != -1) {
        return true; // Found it!
    }
    return false; // Does not exist
}

// Perform deposit after authentication
bool Bank::performDeposit(int accNum, int pin, double amount) {
    int index = findAccountIndex(accNum);
    
    if (index == -1) {
        cout << "\nError: Account not found!" << endl;
        return false;
    }
    
    if (!accounts[index].getIsActive()) {
        cout << "\nError: Account is inactive!" << endl;
        return false;
    }
    
    if (!accounts[index].verifyPin(pin)) {
        cout << "\nInvalid PIN!" << endl;
        return false;
    }
    
    accounts[index].deposit(amount);
    return true;
}

// Perform withdrawal after authentication
bool Bank::performWithdrawal(int accNum, int pin, double amount) {
    int index = findAccountIndex(accNum);
    
    if (index == -1) {
        cout << "\nError: Account not found!" << endl;
        return false;
    }
    
    if (!accounts[index].getIsActive()) {
        cout << "\nError: Account is inactive!" << endl;
        return false;
    }
    
    if (!accounts[index].verifyPin(pin)) {
        cout << "\nError: Invalid PIN!" << endl;
        return false;
    }
    
    return accounts[index].withdraw(amount);
}

// Check balance after authentication
void Bank::checkBalance(int accNum, int pin) {
    int index = findAccountIndex(accNum);
    
    if (index == -1) {
        cout << "\nError: Account not found!" << endl;
        return;
    }
    
    if (!accounts[index].getIsActive()) {
        cout << "\nError: Account is inactive!" << endl;
        return;
    }
    
    if (!accounts[index].verifyPin(pin)) {
        cout << "\nError: Invalid PIN!" << endl;
        return;
    }
    
    cout << "\nYour current balance: Rs. " << accounts[index].getBalance() << endl;
}

// Update account information
void Bank::updateAccountInfo(int accNum, int pin) {
    int index = findAccountIndex(accNum);
    
    if (index == -1) {
        cout << "\nError: Account not found!" << endl;
        return;
    }
    
    if (!accounts[index].verifyPin(pin)) {
        cout << "\nError: Invalid PIN!" << endl;
        return;
    }
    
    int choice;
    cout << "\n--- Update Account ---" << endl;
    cout << "1. Update Name" << endl;
    cout << "2. Update PIN" << endl;
    cout << "Enter choice: ";
    cin >> choice;
    cin.ignore();
    
    if (choice == 1) {
        char newName[50];
        cout << "Enter new name: ";
        cin.getline(newName, 50);
        accounts[index].updateName(newName);
    } else if (choice == 2) {
        int newPin;
        cout << "Enter new PIN: ";
        cin >> newPin;
        accounts[index].updatePin(newPin);
    } else {
        cout << "\nError: Invalid choice!" << endl;
    }
}

// Delete (deactivate) account
void Bank::deactivateAccount(int accNum, int pin) {
    int index = findAccountIndex(accNum);
    
    if (index == -1) {
        cout << "\nError: Account not found!" << endl;
        return;
    }
    
    if (!accounts[index].verifyPin(pin)) {
        cout << "\nError: Invalid PIN!" << endl;
        return;
    }
    
    char confirm;
    cout << "\nAre you sure you want to deactivate this account? (y/n): ";
    cin >> confirm;
    
    if (confirm == 'y' || confirm == 'Y') {
        accounts[index].deactivateAccount();
    }
}

// Display all active accounts
void Bank::displayAllAccounts() const { 
    cout << "\n=== ALL ACCOUNTS (Active & Closed) ===" << endl;
    cout << "Acc#\tName\t\tBalance\t\tStatus" << endl;
    cout << "----------------------------------------------------" << endl;

    for (int i = 0; i < accountCount; i++) {
        // 1. Print standard details
        cout << accounts[i].getAccountNumber() << "\t" 
             << accounts[i].getName() << "\t\t" 
             << accounts[i].getBalance() << "\t\t";

        // 2. Check Status and print it
        if (accounts[i].getIsActive()) {
            cout << "[Active]" << endl;
        } else {
            cout << "[CLOSED]" << endl; // <--- Now you will see 1002/1003!
        }
    }
    cout << "----------------------------------------------------" << endl;
}

// Display specific account details
void Bank::displayAccountDetails(int accNum, int pin) {
    int index = findAccountIndex(accNum);
    
    if (index == -1) {
        cout << "\nError: Account not found!" << endl;
        return;
    }
    
    if (!accounts[index].verifyPin(pin)) {
        cout << "\nError: Invalid PIN!" << endl;
        return;
    }
    
    accounts[index].display();
}

// Getters and setters for file operations
int Bank::getAccountCount() const {
    return accountCount; // Files need to save
}

Account& Bank::getAccountByIndex(int index) {
    return accounts[index]; // To Get Folder of Customer's Details
}

void Bank::setAccountCount(int count) {
    accountCount = count; // To Know Total Accounts Have
}

void Bank::setNextAccountNumber(int num) {
    nextAccountNumber = num; // To Set Next Account Number
}

int Bank::getNextAccountNumber() const {
    return nextAccountNumber; // To Get Next Account Number
}

bool Bank::validatePin(int accNum, int pin) {
    // 1. Standard Loop
    for (int i = 0; i < accountCount; i++) {

        // 2. Search: Is this the account number?
        if (accounts[i].getAccountNumber() == accNum) {

            // 3. Check: Does the PIN match?
            if (accounts[i].verifyPin(pin)) {
                return true;  // YES (Success)
            } else {
                return false; // NO (Wrong Password)
            }
        }
    }

    // 4. If loop finishes and we found nothing
    return false;
}