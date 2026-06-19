/*
 * FileHandler.cpp
 * Purpose: Implements text file read/write operations
 */

#include "FileHandler.h"
#include <iostream>
#include <fstream>
#include <cstring> 
using namespace std;

// Save all bank data to text file
void saveBankData(Bank& bank) {
    ofstream outFile("bankdata.txt");
    
    if (!outFile) {
        cout << "\nError: Error opening file for writing!" << endl;
        return;
    }

    outFile << bank.getAccountCount() << endl;
    outFile << bank.getNextAccountNumber() << endl;
    
    // Write each account's data
    for (int i = 0; i < bank.getAccountCount(); i++) {
        Account& acc = bank.getAccountByIndex(i);
        
        outFile << acc.getAccountNumber() << endl;
        outFile << acc.getName() << endl;
        outFile << acc.getPin() << endl;      
        outFile << acc.getBalance() << endl;
        outFile << acc.getIsActive() << endl;
    }
    
    outFile.close();
    cout << "\nData saved successfully!" << endl;
}

// Load bank data from text file
void loadBankData(Bank& bank) {
    ifstream inFile("bankdata.txt");
    
    if (!inFile) {
        cout << "\nNo previous data found. Starting fresh." << endl;
        return;
    }
    
    int count, nextNum;
    inFile >> count;
    inFile >> nextNum;
    
    bank.setAccountCount(count);
    bank.setNextAccountNumber(nextNum);
    
    // Variables to hold data
    int accNum;
    char name[50];
    int pin;        
    double balance;
    bool isActive;
    
    for (int i = 0; i < count; i++) {
        
        inFile >> accNum;
        inFile >> name;
        inFile >> pin;      
        inFile >> balance;
        inFile >> isActive;
        
        // Create account with the LOADED PIN
        Account& acc = bank.getAccountByIndex(i);
        acc = Account(accNum, name, pin, balance); 
        
        if (!isActive) {
            acc.deactivateAccount();
        }
    }
    
    inFile.close();
    cout << "\nPrevious data loaded successfully!" << endl;
}