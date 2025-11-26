#include <iostream>
#include <fstream>
#include <string>
#include <limits>
using namespace std;

const int MAX_ACCOUNTS = 100;

// Arrays to store account information
int accountNumbers[MAX_ACCOUNTS];
string names[MAX_ACCOUNTS];
double balances[MAX_ACCOUNTS];
int totalAccounts = 0;

// Function prototypes
void loadAccounts();
void saveAccounts();
void createAccount();
void deposit();
void withdraw();
void displayAccount();
void displayAllAccounts();
bool isAccountNumberUnique(int accNumber);
int findAccountIndex(int accNumber);
void clearInputBuffer();

int main() {
    loadAccounts(); // Load data from file at start

    int choice;
    do {
        cout << "\n=== Banking System Menu ===\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Display Account\n";
        cout << "5. Display All Accounts\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";

        // Input validation for menu choice
        if (!(cin >> choice)) {
            cout << "Invalid input! Please enter a number between 1-6.\n";
            clearInputBuffer();
            continue;
        }
        cin.ignore(); // Clear newline character after choice input

        switch (choice) {
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: displayAccount(); break;
            case 5: displayAllAccounts(); break;
            case 6: saveAccounts(); cout << "Exiting...\n"; break;
            default: cout << "Invalid choice! Please select 1-6.\n";
        }
    } while (choice != 6);

    return 0;
}

// Clear input buffer
void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Check if account number is unique
bool isAccountNumberUnique(int accNumber) {
    for (int i = 0; i < totalAccounts; i++) {
        if (accountNumbers[i] == accNumber) {
            return false;
        }
    }
    return true;
}

// Find account index by account number
int findAccountIndex(int accNumber) {
    for (int i = 0; i < totalAccounts; i++) {
        if (accountNumbers[i] == accNumber) {
            return i;
        }
    }
    return -1; // Not found
}

// Load accounts from file
void loadAccounts() {
    ifstream infile("accounts.txt");
    if (!infile) {
        cout << "No existing accounts file found. Starting fresh.\n";
        return;
    }

    totalAccounts = 0;
    while (infile >> accountNumbers[totalAccounts]) {
        infile.ignore(); // Ignore space before name
        getline(infile, names[totalAccounts]); // Read full name including spaces
        infile >> balances[totalAccounts];
        infile.ignore(); // Ignore newline at end of line
        totalAccounts++;
        if (totalAccounts >= MAX_ACCOUNTS) {
            cout << "Warning: Maximum account limit reached. Some accounts may not be loaded.\n";
            break;
        }
    }
    infile.close();
    cout << "Loaded " << totalAccounts << " accounts from file.\n";
}

// Save accounts to file
void saveAccounts() {
    ofstream outfile("accounts.txt");
    if (!outfile) {
        cout << "Error: Cannot save accounts to file!\n";
        return;
    }

    for (int i = 0; i < totalAccounts; i++) {
        outfile << accountNumbers[i] << " " << names[i] << " " << balances[i] << endl;
    }
    outfile.close();
    cout << "Accounts saved successfully!\n";
}

// Create a new account
void createAccount() {
    if (totalAccounts >= MAX_ACCOUNTS) {
        cout << "Error: Cannot create more accounts! Maximum limit (" << MAX_ACCOUNTS << ") reached.\n";
        return;
    }

    int accNumber;
    cout << "Enter account number: ";

    // Validate account number input
    if (!(cin >> accNumber) || accNumber <= 0) {
        cout << "Invalid account number! Please enter a positive integer.\n";
        clearInputBuffer();
        return;
    }

    // Check if account number is unique
    if (!isAccountNumberUnique(accNumber)) {
        cout << "Error: Account number already exists!\n";
        clearInputBuffer();
        return;
    }

    clearInputBuffer(); // Clear buffer before reading name

    cout << "Enter account holder name: ";
    string name;
    getline(cin, name);

    // Validate name (should not be empty)
    if (name.empty()) {
        cout << "Error: Account holder name cannot be empty!\n";
        return;
    }

    // Check for minimum name length
    if (name.length() < 2) {
        cout << "Error: Name is too short!\n";
        return;
    }

    accountNumbers[totalAccounts] = accNumber;
    names[totalAccounts] = name;
    balances[totalAccounts] = 0.0; // Initial balance
    totalAccounts++;

    cout << "Account created successfully!\n";
}

// Deposit money
void deposit() {
    int acc;
    double amount;

    cout << "Enter account number: ";
    if (!(cin >> acc) || acc <= 0) {
        cout << "Invalid account number!\n";
        clearInputBuffer();
        return;
    }

    int accountIndex = findAccountIndex(acc);
    if (accountIndex == -1) {
        cout << "Account not found!\n";
        clearInputBuffer();
        return;
    }

    cout << "Enter amount to deposit: ";
    if (!(cin >> amount) || amount <= 0) {
        cout << "Invalid amount! Please enter a positive number.\n";
        clearInputBuffer();
        return;
    }

    // Validate maximum deposit limit
    if (amount > 1000000) {
        cout << "Error: Deposit amount exceeds maximum limit of 1,000,000!\n";
        return;
    }

    balances[accountIndex] += amount;
    cout << "Deposit successful! New balance: " << balances[accountIndex] << "\n";
}

// Withdraw money
void withdraw() {
    int acc;
    double amount;

    cout << "Enter account number: ";
    if (!(cin >> acc) || acc <= 0) {
        cout << "Invalid account number!\n";
        clearInputBuffer();
        return;
    }

    int accountIndex = findAccountIndex(acc);
    if (accountIndex == -1) {
        cout << "Account not found!\n";
        clearInputBuffer();
        return;
    }

    cout << "Current balance: " << balances[accountIndex] << "\n";
    cout << "Enter amount to withdraw: ";
    if (!(cin >> amount) || amount <= 0) {
        cout << "Invalid amount! Please enter a positive number.\n";
        clearInputBuffer();
        return;
    }

    // Validate withdrawal constraints
    if (amount > balances[accountIndex]) {
        cout << "Error: Insufficient balance! Available: " << balances[accountIndex] << "\n";
        return;
    }

    // Check for minimum balance requirement
    const double MIN_BALANCE = 10.0;
    if ((balances[accountIndex] - amount) < MIN_BALANCE) {
        cout << "Error: Withdrawal would leave balance below minimum requirement of " << MIN_BALANCE << "\n";
        return;
    }

    // Validate maximum withdrawal limit
    if (amount > 50000) {
        cout << "Error: Withdrawal amount exceeds maximum limit of 50,000!\n";
        return;
    }

    balances[accountIndex] -= amount;
    cout << "Withdrawal successful! New balance: " << balances[accountIndex] << "\n";
}

// Display a single account
void displayAccount() {
    int acc;

    cout << "Enter account number: ";
    if (!(cin >> acc) || acc <= 0) {
        cout << "Invalid account number!\n";
        clearInputBuffer();
        return;
    }

    int accountIndex = findAccountIndex(acc);
    if (accountIndex == -1) {
        cout << "Account not found!\n";
        clearInputBuffer();
        return;
    }

    cout << "\n--- Account Details ---\n";
    cout << "Account Number: " << accountNumbers[accountIndex] << "\n";
    cout << "Name: " << names[accountIndex] << "\n";
    cout << "Balance: " << balances[accountIndex] << "\n";
}

// Display all accounts
void displayAllAccounts() {
    if (totalAccounts == 0) {
        cout << "No accounts found!\n";
        return;
    }

    cout << "\n--- All Accounts (" << totalAccounts << " accounts) ---\n";
    double totalBalance = 0;
    for (int i = 0; i < totalAccounts; i++) {
        cout << "Account: " << accountNumbers[i]
             << " | Name: " << names[i]
             << " | Balance: " << balances[i] << endl;
        totalBalance += balances[i];
    }
    cout << "Total balance across all accounts: " << totalBalance << "\n";
}
