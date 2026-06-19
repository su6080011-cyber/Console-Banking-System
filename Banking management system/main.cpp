/*
 * main.cpp
 * Purpose: Main program driver with menu system and flow control
 */

#include <iostream>
#include <cstring>
#include "Bank.h"
#include "FileHandler.h"

using namespace std;

// Function prototypes
void displayMainMenu();
void displayAccountMenu();
void handleCreateAccount(Bank& bank);
void handleAccountOperations(Bank& bank);
void clearScreen();
void pressEnterToContinue();

int main() {
    Bank bank;
    
    // Load existing data if available
    loadBankData(bank);
    
    int choice;
    bool running = true;
    
    cout << "\n|====================================|" << endl;
    cout << "|  BANKING MANAGEMENT SYSTEM v1.0    |" << endl;
    cout << "|====================================|" << endl;
    
    while (running) {
        displayMainMenu();
        cout << "\nEnter your choice: ";
        cin >> choice;
        cin.ignore(); // Clear newline
        
        switch (choice) {
            case 1:
                handleCreateAccount(bank);
                break;
                
            case 2:
                handleAccountOperations(bank);
                break;
                
            case 3:
                bank.displayAllAccounts();
                pressEnterToContinue();
                break;
                
            case 4:
                saveBankData(bank);
                pressEnterToContinue();
                break;
                
            case 5:
                saveBankData(bank);
                cout << "\nThank you for using our banking system!" << endl;
                running = false;
                break;
                
            default:
                cout << "\nInvalid choice! Please try again." << endl;
                pressEnterToContinue();
        }
    }
    
    return 0;
}

// Display main menu
void displayMainMenu() {
    cout << "\n========== MAIN MENU ==========" << endl;
    cout << "1. Create New Account" << endl;
    cout << "2. Account Operations (Login Required)" << endl;
    cout << "3. View All Accounts" << endl;
    cout << "4. Save Data" << endl;
    cout << "5. Exit" << endl;
    cout << "===============================" << endl;
}

// Display account operations menu
void displayAccountMenu() {
    cout << "\n===== ACCOUNT OPERATIONS =====" << endl;
    cout << "1. Deposit Money" << endl;
    cout << "2. Withdraw Money" << endl;
    cout << "3. Check Balance" << endl;
    cout << "4. View Account Details" << endl;
    cout << "5. Update Account Info" << endl;
    cout << "6. Deactivate Account" << endl;
    cout << "7. Back to Main Menu" << endl;
    cout << "==============================" << endl;
}

// Handle account creation
void handleCreateAccount(Bank& bank) {
    char name[50];
    int pin;
    double initialDeposit;
    
    cout << "\n--- Create New Account ---" << endl;
    
    cout << "Enter account holder name: ";
    cin.getline(name, 50);
    
    // Input validation for PIN
    do {
        cout << "Enter 4-digit PIN: ";
        cin >> pin;
        
        if (pin < 1000 || pin > 9999) {
            cout << "Error: PIN must be 4 digits!" << endl;
        }
    } while (pin < 1000 || pin > 9999);
    
    // Input validation for initial deposit
    do {
        cout << "Enter initial deposit (minimum Rs. 500): ";
        cin >> initialDeposit;
        
        if (initialDeposit < 500) {
            cout << "Error: Minimum deposit must be Rs. 500!" << endl;
        }
    } while (initialDeposit < 500);
    
    bank.createAccount(name, pin, initialDeposit);
    pressEnterToContinue();
}

// Handle account operations (requires login)
void handleAccountOperations(Bank& bank) {
    int accNum;
    int pin;
    int choice;

    cout << "\n--- Account Login ---" << endl;
    cout << "Enter account number: ";
    cin >> accNum;

    // CHECK 1: DOES ACCOUNT EXIST?
    // If not, stop immediately. Don't ask for PIN.
    if (!bank.accountExists(accNum)) {
        cout << "\nError: Account " << accNum << " not found!" << endl;
        return; // Go back to Main Menu
    }

    // CHECK 2: NOW ASK FOR PIN (Loop until correct)
    bool loggedIn = false;
    while (!loggedIn) {
        cout << "Enter PIN: ";
        cin >> pin;

        if (bank.validatePin(accNum, pin)) {
            loggedIn = true;
            cout << "\nLogin successful!" << endl;
        } else {
            cout << "Invalid PIN. Please try again." << endl;
        }
    }

    while (loggedIn) {
        displayAccountMenu();
        cout << "\nEnter your choice: ";
        cin >> choice;
        
        double amount;
        
        switch (choice) {
            case 1: // Deposit
                cout << "Enter amount to deposit: ";
                cin >> amount;
                bank.performDeposit(accNum, pin, amount);
                pressEnterToContinue();
                break;
                
            case 2: // Withdraw
                cout << "Enter amount to withdraw: ";
                cin >> amount;
                bank.performWithdrawal(accNum, pin, amount);
                pressEnterToContinue();
                break;
                
            case 3: // Check balance
                bank.checkBalance(accNum, pin);
                pressEnterToContinue();
                break;
                
            case 4: // View details
                bank.displayAccountDetails(accNum, pin);
                pressEnterToContinue();
                break;
                
            case 5: // Update info
                bank.updateAccountInfo(accNum, pin);
                pressEnterToContinue();
                break;
                
            case 6: // Delete account
                bank.deactivateAccount(accNum, pin);
                pressEnterToContinue();
                break;
                
            case 7: // Logout
                cout << "\nLogging out..." << endl;
                loggedIn = false;
                break;
                
            default:
                cout << "\nInvalid choice!" << endl;
                pressEnterToContinue();
        }
    }
}

// Utility function to pause execution
void pressEnterToContinue() {
    cout << "\nPress Enter to continue...";
    cin.ignore();
    cin.get();
}

// Simple screen clear (works on most systems)
void clearScreen() {
    cout << "\n\n\n";
}