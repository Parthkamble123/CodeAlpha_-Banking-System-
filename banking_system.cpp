#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <ctime>

using namespace std;

// Helper to get current timestamp
string getCurrentTimestamp() {
    time_t now = time(0);
    string dt = ctime(&now);
    if (!dt.empty() && dt.back() == '\n') {
        dt.pop_back(); // Remove newline character
    }
    return dt;
}

enum TransactionType {
    DEPOSIT,
    WITHDRAWAL,
    TRANSFER_IN,
    TRANSFER_OUT
};

string transactionTypeToString(TransactionType type) {
    switch (type) {
        case DEPOSIT: return "Deposit";
        case WITHDRAWAL: return "Withdrawal";
        case TRANSFER_IN: return "Transfer In";
        case TRANSFER_OUT: return "Transfer Out";
        default: return "Unknown";
    }
}

class Transaction {
private:
    int transactionId;
    string timestamp;
    double amount;
    TransactionType type;
    string description;
    
    static int nextTransactionId;

public:
    Transaction(double amt, TransactionType t, string desc) {
        transactionId = nextTransactionId++;
        timestamp = getCurrentTimestamp();
        amount = amt;
        type = t;
        description = desc;
    }

    void display() const {
        cout << left << setw(10) << transactionId 
             << left << setw(25) << timestamp 
             << left << setw(15) << transactionTypeToString(type) 
             << left << setw(10) << amount 
             << description << endl;
    }
};

// Initialize static member
int Transaction::nextTransactionId = 1;


class Account {
private:
    int accountId;
    double balance;
    vector<Transaction> transactionHistory;
    
    static int nextAccountId;

public:
    Account() {
        accountId = nextAccountId++;
        balance = 0.0;
    }

    int getAccountId() const { return accountId; }
    double getBalance() const { return balance; }

    void deposit(double amount, string description = "Regular Deposit") {
        if (amount <= 0) {
            cout << "Invalid amount for deposit." << endl;
            return;
        }
        balance += amount;
        transactionHistory.push_back(Transaction(amount, DEPOSIT, description));
        cout << "Successfully deposited $" << amount << ". New Balance: $" << balance << endl;
    }

    bool withdraw(double amount, string description = "Regular Withdrawal") {
        if (amount <= 0) {
            cout << "Invalid amount for withdrawal." << endl;
            return false;
        }
        if (balance >= amount) {
            balance -= amount;
            transactionHistory.push_back(Transaction(amount, WITHDRAWAL, description));
            cout << "Successfully withdrew $" << amount << ". New Balance: $" << balance << endl;
            return true;
        } else {
            cout << "Insufficient funds. Current Balance: $" << balance << endl;
            return false;
        }
    }

    bool transferTo(Account* toAccount, double amount) {
        if (amount <= 0) {
            cout << "Invalid amount for transfer." << endl;
            return false;
        }
        if (balance >= amount) {
            balance -= amount;
            
            // Log outbound transfer
            string descOut = "Transfer to Acc " + to_string(toAccount->getAccountId());
            transactionHistory.push_back(Transaction(amount, TRANSFER_OUT, descOut));
            
            // Perform inbound transfer on destination
            string descIn = "Transfer from Acc " + to_string(accountId);
            toAccount->receiveTransfer(amount, descIn);
            
            cout << "Successfully transferred $" << amount << " to Account ID " << toAccount->getAccountId() << endl;
            return true;
        } else {
            cout << "Insufficient funds for transfer." << endl;
            return false;
        }
    }
    
    void receiveTransfer(double amount, string description) {
        balance += amount;
        transactionHistory.push_back(Transaction(amount, TRANSFER_IN, description));
    }

    void viewRecentTransactions() const {
        cout << "\nTransaction History for Account ID: " << accountId << endl;
        cout << "--------------------------------------------------------------------------------" << endl;
        cout << left << setw(10) << "Txn ID" 
             << left << setw(25) << "Date" 
             << left << setw(15) << "Type" 
             << left << setw(10) << "Amount" 
             << "Description" << endl;
        cout << "--------------------------------------------------------------------------------" << endl;
        if (transactionHistory.empty()) {
            cout << "No transactions to display." << endl;
        } else {
            for (const auto& txn : transactionHistory) {
                txn.display();
            }
        }
        cout << "--------------------------------------------------------------------------------" << endl;
    }

    void displayAccountInfo() const {
        cout << "Account ID: " << accountId << " | Current Balance: $" << balance << endl;
    }
};

// Initialize static member
int Account::nextAccountId = 1001;


class Customer {
private:
    int customerId;
    string name;
    string contact;
    vector<Account*> accounts;
    
    static int nextCustomerId;

public:
    Customer(string n, string c) {
        customerId = nextCustomerId++;
        name = n;
        contact = c;
    }

    ~Customer() {
        for (Account* acc : accounts) {
            delete acc;
        }
    }

    int getCustomerId() const { return customerId; }
    string getName() const { return name; }

    void createAccount() {
        Account* newAccount = new Account();
        accounts.push_back(newAccount);
        cout << "Successfully created new account (ID: " << newAccount->getAccountId() << ") for Customer: " << name << endl;
    }

    Account* getAccount(int accId) {
        for (Account* acc : accounts) {
            if (acc->getAccountId() == accId) {
                return acc;
            }
        }
        return nullptr;
    }
    
    void displayCustomerInfo() const {
        cout << "\n=============================================" << endl;
        cout << "Customer ID : " << customerId << endl;
        cout << "Name        : " << name << endl;
        cout << "Contact     : " << contact << endl;
        cout << "Accounts    : " << accounts.size() << " total" << endl;
        cout << "=============================================" << endl;
        if (accounts.empty()) {
            cout << "No accounts open yet." << endl;
        } else {
            for (const auto& acc : accounts) {
                acc->displayAccountInfo();
            }
        }
        cout << "=============================================" << endl;
    }
};

// Initialize static member
int Customer::nextCustomerId = 101;


class BankingSystem {
private:
    vector<Customer*> customers;

public:
    ~BankingSystem() {
        for (Customer* c : customers) {
            delete c;
        }
    }

    void createCustomer() {
        string name, contact;
        cout << "Enter Customer Name: ";
        getline(cin, name);
        cout << "Enter Customer Contact: ";
        getline(cin, contact);
        
        Customer* newCustomer = new Customer(name, contact);
        customers.push_back(newCustomer);
        cout << "Customer created successfully with ID: " << newCustomer->getCustomerId() << endl;
    }

    Customer* findCustomer(int custId) {
        for (Customer* c : customers) {
            if (c->getCustomerId() == custId) {
                return c;
            }
        }
        return nullptr;
    }

    Account* findAccountGlobally(int accId) {
        for (Customer* c : customers) {
            Account* acc = c->getAccount(accId);
            if (acc != nullptr) {
                return acc;
            }
        }
        return nullptr;
    }

    void manageCustomerMenu() {
        int custId;
        cout << "Enter Customer ID: ";
        cin >> custId;
        
        Customer* customer = findCustomer(custId);
        if (!customer) {
            cout << "Customer not found." << endl;
            return;
        }

        int choice;
        do {
            cout << "\n--- Customer Operations (" << customer->getName() << ") ---" << endl;
            cout << "1. Create New Account\n";
            cout << "2. View Customer & Account Info\n";
            cout << "3. Select Account to Manage\n";
            cout << "4. Back to Main Menu\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    customer->createAccount();
                    break;
                case 2:
                    customer->displayCustomerInfo();
                    break;
                case 3:
                    manageAccountMenu(customer);
                    break;
                case 4:
                    return;
                default:
                    cout << "Invalid choice." << endl;
            }
        } while (choice != 4);
    }

    void manageAccountMenu(Customer* customer) {
        int accId;
        cout << "Enter Account ID: ";
        cin >> accId;
        
        Account* account = customer->getAccount(accId);
        if (!account) {
            cout << "Account not found for this customer." << endl;
            return;
        }

        int choice;
        do {
            cout << "\n--- Account Operations (Acc ID: " << account->getAccountId() << ") ---" << endl;
            cout << "Balance: $" << account->getBalance() << endl;
            cout << "1. Deposit\n";
            cout << "2. Withdraw\n";
            cout << "3. Transfer Funds\n";
            cout << "4. View Transaction History\n";
            cout << "5. Go Back\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
                case 1: {
                    double amt;
                    cout << "Enter amount to deposit: ";
                    cin >> amt;
                    account->deposit(amt);
                    break;
                }
                case 2: {
                    double amt;
                    cout << "Enter amount to withdraw: ";
                    cin >> amt;
                    account->withdraw(amt);
                    break;
                }
                case 3: {
                    int toAccId;
                    double amt;
                    cout << "Enter destination Account ID: ";
                    cin >> toAccId;
                    cout << "Enter amount to transfer: ";
                    cin >> amt;
                    
                    Account* destAccount = findAccountGlobally(toAccId);
                    if (!destAccount) {
                        cout << "Destination account not found." << endl;
                    } else if (destAccount == account) {
                        cout << "Cannot transfer to the same account." << endl;
                    } else {
                        account->transferTo(destAccount, amt);
                    }
                    break;
                }
                case 4:
                    account->viewRecentTransactions();
                    break;
                case 5:
                    return;
                default:
                    cout << "Invalid choice." << endl;
            }
        } while (choice != 5);
    }

    void start() {
        int choice;
        do {
            cout << "\n=========== BANKING SYSTEM MAIN MENU ===========" << endl;
            cout << "1. Create New Customer\n";
            cout << "2. Manage Customer & Accounts\n";
            cout << "3. View All Customers\n";
            cout << "4. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;
            cin.ignore(); // clear the newline from buffer for subsequent string inputs

            switch (choice) {
                case 1:
                    createCustomer();
                    break;
                case 2:
                    manageCustomerMenu();
                    break;
                case 3:
                    if (customers.empty()) {
                        cout << "No customers in the system." << endl;
                    } else {
                        cout << "\nList of all customers:" << endl;
                        for (Customer* c : customers) {
                            cout << "ID: " << c->getCustomerId() << " | Name: " << c->getName() << endl;
                        }
                    }
                    break;
                case 4:
                    cout << "Exiting Banking System. Goodbye!" << endl;
                    break;
                default:
                    if (cin.fail()) {
                        cin.clear();
                        cin.ignore(10000, '\n');
                    }
                    cout << "Invalid choice. Try again." << endl;
            }
        } while (choice != 4);
    }
};

int main() {
    BankingSystem bank;
    bank.start();
    return 0;
}
