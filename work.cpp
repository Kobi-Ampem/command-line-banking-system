#include <iostream>
#include <string>
#include <vector>
#include <cstdlib> // For rand()
#include <ctime>   // For time()
using namespace std;

// Base class for a bank account
class BankAccount {
protected:
    string accountHolder;
    string accountNumber;
    string password;
    string pin; // New: 4-digit PIN
    double balance;
    vector<string> transactionHistory;

public:
    // Constructor
    BankAccount(string name, string accNum, string pass, string pinCode, double initialBalance = 0.0)
        : accountHolder(name), accountNumber(accNum), password(pass), pin(pinCode), balance(initialBalance) {}

    virtual ~BankAccount() {}



// Authenticate the user using PIN
bool authenticate() const {
    string enteredPin;
    cout << "Enter 4-digit PIN : ";
    cin >> enteredPin;
    
    if (enteredPin == pin)
        return true;
    
    cout << "Incorrect PIN. Authentication failed.\n";
    return false;
}



    // Deposit money into the account
void deposit(double amount) {
    if (authenticate()) {
        balance += amount;
        transactionHistory.push_back("Deposited GHS " + to_string(amount));
        cout << "Deposit successful. New Balance: GHS " << balance << endl;
    } else {
        cout << "Authentication failed. Deposit aborted.\n";
    }
}



    // Withdraw money (must have enough balance)
        virtual void withdraw(double amount) {
        if (!authenticate()) {
            cout << "Authentication failed. Withdrawal aborted.\n";
            return;
        }

        if (amount <= balance) {
            balance -= amount;
            transactionHistory.push_back("Withdrew GHS " + to_string(amount));
            cout << "Withdrawal successful. New Balance: GHS " << balance << endl;
        } else {
            cout << "Insufficient balance.\n";
        }
    }

     


    // Show basic account info
    virtual void displayInfo() const {
        cout << "Account Holder: " << accountHolder << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Account Balance: GHS " << balance << endl;
    }

    // Get the account number
    string getAccountNumber() const {
        return accountNumber;
    }

    // Check if password is correct
    bool checkPassword(const string& pass) const {
        return password == pass;
    }

    // Check if PIN is correct
    bool checkPin(const string& enteredPin) const {
        return pin == enteredPin;
    }

    // Change the account password
    void changePassword() {
        string oldPass, newPass;
        cout << "Enter current password: ";
        cin >> oldPass;
        if (oldPass == password) {
            cout << "Enter new password: ";
            cin >> newPass;
            password = newPass;
            cout << "Password changed successfully.\n";
        } else {
            cout << "Incorrect current password.\n";
        }
    }

    // Change the account PIN
    void changePin() {
        string oldPin, newPin;
        cout << "Enter current PIN: ";
        cin >> oldPin;
        if (oldPin == pin) {
            cout << "Enter new 4-digit PIN: ";
            cin >> newPin;
            if (newPin.length() == 4){
                pin = newPin;
                cout << "PIN changed successfully.\n";
            }
            
        } else {
            cout << "PIN must be 4 digits.\n";
        }
    }

    // Show all transaction history
    void displayTransactionHistory() const {
        if (transactionHistory.empty()) {
            cout << "No transactions yet.\n";
        } else {
            cout << "Transaction History:\n";
            for (const string& entry : transactionHistory) {
                cout << "- " << entry << endl;
            }
        }
    }
};

// Derived class for savings account (adds interest feature)
class SavingsAccount : public BankAccount {
public:
    SavingsAccount(string name, string accNum, string pass, string pinCode, double initialBalance = 0.0)
        : BankAccount(name, accNum, pass, pinCode, initialBalance) {}

    // Add interest to balance
    void applyInterest(double rate) {
        double interest = balance * rate / 100;
        balance += interest;
        transactionHistory.push_back("Interest applied: GHS " + to_string(interest));
        cout << "Interest of GHS " << interest << " added. New Balance: GHS " << balance << endl;
    }
};

// Stores all created accounts
vector<BankAccount*> accounts;

// Search for account by account number
BankAccount* findAccount(const string& accNum) {
    for (BankAccount* acc : accounts) {
        if (acc->getAccountNumber() == accNum)
            return acc;
    }
    return nullptr;
}

// Generate a 10-digit random account number
string generateAccountNumber() {
    string accNum = "";
    for (int i = 0; i < 10; ++i) {
        accNum += to_string(rand() % 10);
    }
    return accNum;
}

// Create a new account
void createAccount() {
    string name, pass, pin;
    double initialDeposit;

    cout << "Enter account holder name: ";
    cin.ignore();
    getline(cin, name);

     int type;
    cout << "Enter account type (1 - Savings, 2 - Normal): ";
    cin >> type;

    cout << "Set account password: ";
    cin.ignore();
    getline(cin, pass);

    cout << "Set 4-digit PIN: ";
    cin >> pin;

    cout << "Enter initial deposit: GHS ";
    cin >> initialDeposit;

    string accNum = generateAccountNumber();
    cout << "Generated Account Number: " << accNum << endl;

   

    BankAccount* newAcc;
    if (type == 1)
        newAcc = new SavingsAccount(name, accNum, pass, pin, initialDeposit);
    else
        newAcc = new BankAccount(name, accNum, pass, pin, initialDeposit);

    accounts.push_back(newAcc);
    cout << "Account created successfully!\n";
}

// Sign in to existing account (checks password and PIN)
BankAccount* signIn() {
    string accNum, pass, pin;
    cout << "Enter account number: ";
    cin.ignore();
    getline(cin, accNum);

    cout << "Enter password: ";
    //cin.ignore();
    getline(cin, pass);

  /* cout << "Enter 4-digit PIN: ";
   //cin.ignore();
    getline(cin, pin);
    */
    

    BankAccount* acc = findAccount(accNum);
    if (acc && acc->checkPassword(pass) /*&& acc->checkPin(pin)*/) {
        cout << "Sign in successful!\n";
        return acc;
    } else {
        cout << "Invalid credentials.\n";
        return nullptr;
    }
}

int main() {
    srand(static_cast<unsigned int>(time(0))); // Seed random number generator
    BankAccount* currentUser = nullptr;
    int option;

    do {
        // Display menu
        cout << "\nABC BANK GHANA\n";
        cout << "1. Create Account\n";
        cout << "2. Sign In\n";
        cout << "3. Deposit\n";
        cout << "4. Withdraw\n";
        cout << "5. Display Account Info\n";
        cout << "6. Apply Interest (Savings Only)\n";
        cout << "7. Change Password\n";
        cout << "8. View Transaction History\n";
        cout << "9. Change PIN\n";
        cout << "10. Exit\n";
        cout << "Enter option: ";
        cin >> option;

        switch (option) {
        case 1:
            createAccount();
            break;
        case 2:
            currentUser = signIn();
            break;
        case 3:
            if (currentUser) {
                double amt;
                cout << "Enter amount to deposit: GHS ";
                cin >> amt;
                currentUser->deposit(amt);
            } else {
                cout << "Please sign in first.\n";
            }
            break;
        case 4:
            if (currentUser) {
                double amt;
                cout << "Enter amount to withdraw: GHS ";
                cin >> amt;
                currentUser->withdraw(amt);
            } else {
                cout << "Please sign in first.\n";
            }
            break;
        case 5:
            if (currentUser)
                if(currentUser->authenticate())
                currentUser->displayInfo();
                else
                 cout << "Authentication failed. Cannot display account info.\n";

            else
                cout << "Please sign in first.\n";
            break;
        case 6:
            if (currentUser) {
                SavingsAccount* sa = dynamic_cast<SavingsAccount*>(currentUser);
                if (sa) {
                    double rate;
                    cout << "Enter interest rate: ";
                    cin >> rate;
                    sa->applyInterest(rate);
                } else {
                    cout << "This feature is for Savings Accounts only.\n";
                }
            } else {
                cout << "Please sign in first.\n";
            }
            break;
        case 7:
            if (currentUser)
                currentUser->changePassword();
            else
                cout << "Please sign in first.\n";
            break;
       case 8:
    if (currentUser) {
        if (currentUser->authenticate())
            currentUser->displayTransactionHistory();
        else
            cout << "Authentication failed. Cannot show transaction history.\n";
    } else {
        cout << "Please sign in first.\n";
    }
    break;

        case 9:
            if (currentUser)
                currentUser->changePin();
              
            else
                cout << "Please sign in first.\n";
            break;
        case 10:
            cout << "Thank you for banking with us!\n";
            break;
        default:
            cout << "Invalid option.\n";
        }
    } while (option != 10);

    // Clean up heap memory
    for (BankAccount* acc : accounts)
        delete acc;

    return 0;
}
