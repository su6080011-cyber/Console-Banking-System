/*
 * Account.cpp
 * Purpose: Implements Account class member functions
 */

#include "Account.h"
#include <iostream>
#include <cstring>
using namespace std;

// Default constructor
Account::Account() {
    accountNumber = 0;
    strcpy(holderName, "");
    pin = 0;
    balance = 0.0;
    isActive = false;
}

// Parameterized constructor
Account::Account(int accNum, const char* name, int pinCode, double initialBalance) {
    accountNumber = accNum;
    strncpy(holderName, name, 49);
    holderName[49] = '\0';
    pin = pinCode;
    balance = initialBalance;
    isActive = true;
}

// Deposit money into account
void Account::deposit(double amount) {
    if (amount > 0) {
        balance += amount;
        cout << "\nDeposit successful! New balance: Rs. " << balance << endl;
    } else {
        cout << "\nError: Invalid amount. Deposit failed." << endl;
    }
}

// Withdraw money from account
bool Account::withdraw(double amount) {
    if (amount <= 0) {
        cout << "\nError: Invalid amount." << endl;
        return false;
    }
    
    if (amount > balance) {
        cout << "\nError: Insufficient balance!" << endl;
        return false;
    }
    
    balance -= amount;
    cout << "\n  Withdrawal successful! New balance: Rs. " << balance << endl;
    return true;
}

// Display full account details
void Account::display() const {
    cout << "\n========== ACCOUNT DETAILS ==========" << endl;
    cout << "Account Number : " << accountNumber << endl;
    cout << "Account Holder : " << holderName << endl;
    cout << "Balance        : Rs. " << balance << endl;
    cout << "Status         : " << (isActive ? "Active" : "Inactive") << endl;
    cout << "=====================================" << endl;
}

// Display brief account info (for listing)
void Account::displayBrief() const {
    cout << accountNumber << "\t\t" << holderName << "\t\tRs. " << balance << endl;
}

// Getter for account number
int Account::getAccountNumber() const {
    return accountNumber;
}

// Getter for balance
double Account::getBalance() const {
    return balance;
}

// Getter for active status
bool Account::getIsActive() const {
    return isActive;
}

// Verify PIN for authentication
bool Account::verifyPin(int enteredPin) const {
    return (pin == enteredPin);
}

// Update account holder name
void Account::updateName(const char* newName) {
    strncpy(holderName, newName, 49);
    holderName[49] = '\0';
    cout << "\nName updated successfully!" << endl;
}

// Update PIN
void Account::updatePin(int newPin) {
    pin = newPin;
    cout << "\nPIN updated successfully!" << endl;
}

// Deactivate account
void Account::deactivateAccount() {
    isActive = false;
    cout << "\nAccount deactivated." << endl;
}

const char* Account::getName() const {
    return holderName; 
}

int Account::getPin() const {
    return pin;
}