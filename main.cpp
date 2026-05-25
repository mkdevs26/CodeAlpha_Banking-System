#include <iostream>
#include <fstream>
#include <string>

using namespace std;

const int MAX_CUSTOMERS = 100;
const int MAX_TRANSACTIONS = 100;

class Transaction {
public:
    string type;
    double amount;
    double balance;
};

class Account {
public:
    int accountNumber;
    double balance;
    Transaction transactions[MAX_TRANSACTIONS];
    int transactionCount;

    Account() {
        accountNumber = 0;
        balance = 0;
        transactionCount = 0;
    }

    void addTransaction(string type, double amount) {
        if (transactionCount >= MAX_TRANSACTIONS) return;

        transactions[transactionCount].type = type;
        transactions[transactionCount].amount = amount;
        transactions[transactionCount].balance = balance;
        transactionCount++;
    }

    void deposit(double amount) {
        if (amount <= 0) {
            cout << "Invalid amount!\n";
            return;
        }

        balance += amount;
        addTransaction("Deposit", amount);
        cout << "Deposit successful!\n";
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            cout << "Invalid amount!\n";
            return;
        }

        if (amount > balance) {
            cout << "Insufficient balance!\n";
            return;
        }

        balance -= amount;
        addTransaction("Withdraw", amount);
        cout << "Withdraw successful!\n";
    }

    void showTransactions() {
        if (transactionCount == 0) {
            cout << "No transactions found.\n";
            return;
        }

        cout << "\nTransaction History:\n";
        for (int i = 0; i < transactionCount; i++) {
            cout << i + 1 << ". "
                 << transactions[i].type
                 << " | Amount: " << transactions[i].amount
                 << " | Balance: " << transactions[i].balance << endl;
        }
    }
};

class Customer {
public:
    int customerID;
    string name;
    Account account;
};

Customer customers[MAX_CUSTOMERS];
int customerCount = 0;

// ---------------- UTIL ----------------

int findCustomer(int accNo) {
    for (int i = 0; i < customerCount; i++) {
        if (customers[i].account.accountNumber == accNo)
            return i;
    }
    return -1;
}

// ---------------- INPUT SAFETY ----------------

bool safeInputInt(int &x) {
    cin >> x;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return false;
    }
    return true;
}

bool safeInputDouble(double &x) {
    cin >> x;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        return false;
    }
    return true;
}

// ---------------- FILE HANDLING ----------------

void saveToFile() {
    ofstream fout("bank.txt");

    fout << customerCount << endl;

    for (int i = 0; i < customerCount; i++) {
        fout << customers[i].customerID << endl;
        fout << customers[i].name << endl;
        fout << customers[i].account.accountNumber << endl;
        fout << customers[i].account.balance << endl;
        fout << customers[i].account.transactionCount << endl;

        for (int j = 0; j < customers[i].account.transactionCount; j++) {
            fout << customers[i].account.transactions[j].type << endl;
            fout << customers[i].account.transactions[j].amount << endl;
            fout << customers[i].account.transactions[j].balance << endl;
        }
    }
}

void loadFromFile() {
    ifstream fin("bank.txt");

    if (!fin) {
        cout << "No saved data found.\n";
        return;
    }

    fin >> customerCount;
    fin.ignore();

    for (int i = 0; i < customerCount; i++) {
        fin >> customers[i].customerID;
        fin.ignore();

        getline(fin, customers[i].name);

        fin >> customers[i].account.accountNumber;
        fin >> customers[i].account.balance;
        fin >> customers[i].account.transactionCount;
        fin.ignore();

        for (int j = 0; j < customers[i].account.transactionCount; j++) {
            getline(fin, customers[i].account.transactions[j].type);
            fin >> customers[i].account.transactions[j].amount;
            fin >> customers[i].account.transactions[j].balance;
            fin.ignore();
        }
    }
}

// ---------------- CORE FUNCTIONS ----------------

void createCustomer() {
    if (customerCount >= MAX_CUSTOMERS) return;

    Customer c;

    cout << "Enter Customer ID: ";
    if (!safeInputInt(c.customerID)) return;

    cin.ignore();
    cout << "Enter Name: ";
    getline(cin, c.name);

    cout << "Enter Account Number: ";
    if (!safeInputInt(c.account.accountNumber)) return;

    c.account.balance = 0;

    // ✅ Duplicate checks
    for (int i = 0; i < customerCount; i++) {
        if (customers[i].customerID == c.customerID) {
            cout << "Customer ID already exists!\n";
            return;
        }

        if (customers[i].account.accountNumber == c.account.accountNumber) {
            cout << "Account already exists!\n";
            return;
        }
    }

    customers[customerCount++] = c;

    saveToFile();
    cout << "Customer created!\n";
}

void depositMoney() {
    int accNo;
    double amount;

    cout << "Account Number: ";
    if (!safeInputInt(accNo)) return;

    int idx = findCustomer(accNo);
    if (idx == -1) {
        cout << "Account not found!\n";
        return;
    }

    cout << "Amount: ";
    if (!safeInputDouble(amount)) return;

    customers[idx].account.deposit(amount);
    saveToFile();
}

void withdrawMoney() {
    int accNo;
    double amount;

    cout << "Account Number: ";
    if (!safeInputInt(accNo)) return;

    int idx = findCustomer(accNo);
    if (idx == -1) {
        cout << "Account not found!\n";
        return;
    }

    cout << "Amount: ";
    if (!safeInputDouble(amount)) return;

    customers[idx].account.withdraw(amount);
    saveToFile();
}

void transferMoney() {
    int fromAcc, toAcc;
    double amount;

    cout << "Sender Account: ";
    if (!safeInputInt(fromAcc)) return;

    cout << "Receiver Account: ";
    if (!safeInputInt(toAcc)) return;

    int sender = findCustomer(fromAcc);
    int receiver = findCustomer(toAcc);

    if (sender == -1 || receiver == -1 || sender == receiver) {
        cout << "Invalid account details!\n";
        return;
    }

    cout << "Amount: ";
    if (!safeInputDouble(amount)) return;

    if (amount <= 0) {
        cout << "Invalid amount!\n";
        return;
    }

    if (customers[sender].account.balance < amount) {
        cout << "Insufficient balance!\n";
        return;
    }

    customers[sender].account.balance -= amount;
    customers[receiver].account.balance += amount;

    customers[sender].account.addTransaction("Transfer Sent", amount);
    customers[receiver].account.addTransaction("Transfer Received", amount);

    saveToFile();
    cout << "Transfer successful!\n";
}

void showAccountInfo() {
    int accNo;

    cout << "Account Number: ";
    if (!safeInputInt(accNo)) return;

    int idx = findCustomer(accNo);
    if (idx == -1) {
        cout << "Not found!\n";
        return;
    }

    cout << "\nAccount Number: " << customers[idx].account.accountNumber;
    cout << "\nName: " << customers[idx].name;
    cout << "\nBalance: " << customers[idx].account.balance << endl;
}

void showTransactionHistory() {
    int accNo;

    cout << "Account Number: ";
    if (!safeInputInt(accNo)) return;

    int idx = findCustomer(accNo);
    if (idx == -1) {
        cout << "Not found!\n";
        return;
    }

    customers[idx].account.showTransactions();
}

// ---------------- MAIN ----------------

int main() {
    loadFromFile();

    int choice;

    do {
        cout << "\n===== BANKING SYSTEM =====\n";
        cout << "1. Create Account\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Transfer\n";
        cout << "5. Account Info\n";
        cout << "6. Transactions\n";
        cout << "7. Exit\n";
        cout << "Choice: ";

        if (!safeInputInt(choice)) continue;

        switch (choice) {
            case 1: createCustomer(); break;
            case 2: depositMoney(); break;
            case 3: withdrawMoney(); break;
            case 4: transferMoney(); break;
            case 5: showAccountInfo(); break;
            case 6: showTransactionHistory(); break;
            case 7: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice!\n";
        }

    } while (choice != 7);

    return 0;
}