/*
 * Bank.h
 * Purpose: Declares Bank class that manages multiple accounts using arrays
 * Syllabus concepts: arrays, reference parameters, function overloading
 */

#ifndef BANK_H
#define BANK_H

#include "Account.h"

const int MAX_ACCOUNTS = 100;

class Bank {
private:
    Account accounts[MAX_ACCOUNTS];
    int accountCount;
    int nextAccountNumber;
    
    // Helper function to find account index
    int findAccountIndex(int accNum) const;

public:
    // Constructor
    Bank();
    
    // Account management
    void createAccount(const char* name, int pin, double initialDeposit);
    void createAccount(const char* name, int pin); // Overloaded with default deposit
    
    bool accountExists(int accNum);
    
    // Account operations (require login)
    bool performDeposit(int accNum, int pin, double amount);
    bool performWithdrawal(int accNum, int pin, double amount);
    void checkBalance(int accNum, int pin);
    
    // Update operations
    void updateAccountInfo(int accNum, int pin);
    void deactivateAccount(int accNum, int pin);
    
    // Display operations
    void displayAllAccounts() const;
    void displayAccountDetails(int accNum, int pin);
    
    // Data access for file operations
    int getAccountCount() const;
    Account& getAccountByIndex(int index);
    void setAccountCount(int count);
    void setNextAccountNumber(int num);
    int getNextAccountNumber() const;
    bool validatePin(int accNum, int pin);
};

#endif