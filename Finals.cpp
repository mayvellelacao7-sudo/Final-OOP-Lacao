#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <iomanip>

using namespace std;

class BankUser {
private:
    int accountID;
    string accountName;
    string accountPin;
    double balance;

public:
  
    BankUser(int id, string name, string pin, double bal) {
        accountID = id;
        accountName = name;
        accountPin = pin;
        balance = bal;
    }

    string getName() {
        return accountName;
    }

    string getPin() {
        return accountPin;
    }

    double getBalance() {
        return balance;
    }

    void checkBalance() {
        cout << "\nCurrent Balance: $"
             << fixed << setprecision(2)
             << balance << endl;
    }

    void depositMoney(double amount) {

        if (amount > 0) {
            balance += amount;

            cout << "Deposit Successful!" << endl;
            cout << "New Balance: $" << balance << endl;
        }

        else {
            cout << "Invalid deposit amount." << endl;
        }
    }

    void withdrawMoney(double amount) {

        if (amount <= 0) {
            cout << "Invalid withdrawal amount." << endl;
        }

        else if (amount > balance) {
            cout << "Insufficient Balance!" << endl;
        }

        else {
            balance -= amount;

            cout << "Withdrawal Successful!" << endl;
            cout << "Remaining Balance: $" << balance << endl;
        }
    }

    void changePin(string newPin) {
        accountPin = newPin;

        cout << "PIN changed successfully!" << endl;
    }

    string saveData() {

        stringstream ss;

        ss << accountID << " "
           << accountName << " "
           << accountPin << " "
           << balance;

        return ss.str();
    }
};

vector<BankUser> loadAccounts() {

    vector<BankUser> users;

    ifstream file("accounts.txt");

    if (!file) {
        cout << "File not found." << endl;
        return users;
    }

    int id;
    string name;
    string pin;
    double bal;

    while (file >> id >> name >> pin >> bal) {

        BankUser user(id, name, pin, bal);

        users.push_back(user);
    }

    file.close();

    return users;
}

void saveAccounts(vector<BankUser>& users) {

    ofstream file("accounts.txt");

    for (int i = 0; i < users.size(); i++) {

        file << users[i].saveData() << endl;
    }

    file.close();
}

void showMenu() {

    cout << "\n========== ATM MENU ==========" << endl;
    cout << "1. Check Balance" << endl;
    cout << "2. Deposit Money" << endl;
    cout << "3. Withdraw Money" << endl;
    cout << "4. Change PIN" << endl;
    cout << "5. Save and Exit" << endl;
    cout << "Enter Choice: ";
}

int main() {

    vector<BankUser> users = loadAccounts();

    if (users.empty()) {
        cout << "No accounts available." << endl;
        return 0;
    }

    string enteredName;
    string enteredPin;

    cout << "======= SIMPLE ATM SYSTEM =======" << endl;

    cout << "Enter Account Name: ";
    cin >> enteredName;

    cout << "Enter PIN: ";
    cin >> enteredPin;

    BankUser* currentUser = NULL;

    for (int i = 0; i < users.size(); i++) {

        if (users[i].getName() == enteredName &&
            users[i].getPin() == enteredPin) {

            currentUser = &users[i];
            break;
        }
    }

    if (currentUser == NULL) {

        cout << "Invalid Account Name or PIN." << endl;
        return 0;
    }

    cout << "\nLogin Successful!" << endl;

    int choice;

    do {

        showMenu();
        cin >> choice;

        if (choice == 1) {

            currentUser->checkBalance();
        }

        else if (choice == 2) {

            double depositAmount;

            cout << "Enter amount to deposit: ";
            cin >> depositAmount;

            currentUser->depositMoney(depositAmount);
        }

        else if (choice == 3) {

            double withdrawAmount;

            cout << "Enter amount to withdraw: ";
            cin >> withdrawAmount;

            currentUser->withdrawMoney(withdrawAmount);
        }

        else if (choice == 4) {

            string newPin;

            cout << "Enter new PIN: ";
            cin >> newPin;

            currentUser->changePin(newPin);
        }

        else if (choice == 5) {

            saveAccounts(users);

            cout << "Account data saved successfully." << endl;
            cout << "Thank you for using the ATM System!" << endl;
        }

        else {

            cout << "Invalid choice. Please try again." << endl;
        }

    } while (choice != 5);

    return 0;
}