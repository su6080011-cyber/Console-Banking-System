/*
 * Account.h
 * Purpose: Declares the Account class representing a single bank account
 * Syllabus concepts: class declaration, access specifiers, constructors
 */

#ifndef ACCOUNT_H
#define ACCOUNT_H

class Account {
private:
    int accountNumber;
    char holderName[50];
    int pin;
    double balance;
    bool isActive;

public:
    // Constructors
    Account();
    Account(int accNum, const char* name, int pinCode, double initialBalance);
    
    // Account operations
    void deposit(double amount);
    bool withdraw(double amount);
    void display() const;
    void displayBrief() const;
    
    // Getters
    int getAccountNumber() const;
    double getBalance() const;
    bool getIsActive() const;
    const char* getName() const;
    int getPin() const;          
    
    // Authentication
    bool verifyPin(int enteredPin) const;
    
    // Update operations
    void updateName(const char* newName);
    void updatePin(int newPin);
    void deactivateAccount();
};

#endif