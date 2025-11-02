#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <ctime>
#include <sstream>
using namespace std;

class BankAccount {
public:
    string username;
    string password;
    double balance;

    BankAccount() {
        balance = 0.0;
    }

    void createAccount() {
        cout << "Enter username: ";
        cin >> username;
        cout << "Enter password: ";
        cin >> password;

        ofstream file("accounts.txt", ios::app);
        file << username << "," << password << "," << balance << endl;
        file.close();
        cout << "\n✅ Account created successfully!\n";
    }

    bool login() {
        cout << "Enter username: ";
        cin >> username;
        cout << "Enter password: ";
        cin >> password;

        ifstream file("accounts.txt");
        string line;
        while (getline(file, line)) {
            string u, p;
            double b;
            stringstream ss(line);
            getline(ss, u, ',');
            getline(ss, p, ',');
            ss >> b;
            if (u == username && p == password) {
                balance = b;
                cout << "\n✅ Login successful!\n";
                return true;
            }
        }
        cout << "\n❌ Invalid username or password.\n";
        return false;
    }

    void deposit() {
        double amount;
        cout << "Enter amount to deposit: ";
        cin >> amount;
        balance += amount;
        saveAccount();
        logTransaction("Deposit", amount);
        cout << "💰 Deposited successfully! New balance: " << balance << endl;
    }

    void withdraw() {
        double amount;
        cout << "Enter amount to withdraw: ";
        cin >> amount;

        if (amount > balance) {
            cout << "❌ Insufficient balance!\n";
            return;
        }

        balance -= amount;
        saveAccount();
        logTransaction("Withdrawal", amount);
        cout << "💵 Withdrawn successfully! New balance: " << balance << endl;
    }

    void viewBalance() const {
        cout << fixed << setprecision(2);
        cout << "\n💳 Account Balance: ₹" << balance << endl;
    }

    void transactionHistory() const {
        string filename = username + "_history.txt";
        ifstream file(filename);
        if (!file) {
            cout << "No transactions found.\n";
            return;
        }

        cout << "\n📜 Transaction History:\n";
        cout << "-------------------------------------------\n";
        string line;
        while (getline(file, line)) {
            cout << line << endl;
        }
        cout << "-------------------------------------------\n";
        file.close();
    }

private:
    void saveAccount() {
        ifstream infile("accounts.txt");
        ofstream temp("temp.txt");

        string line;
        while (getline(infile, line)) {
            string u, p;
            double b;
            stringstream ss(line);
            getline(ss, u, ',');
            getline(ss, p, ',');
            ss >> b;

            if (u == username) {
                temp << username << "," << password << "," << balance << endl;
            } else {
                temp << line << endl;
            }
        }
        infile.close();
        temp.close();
        remove("accounts.txt");
        rename("temp.txt", "accounts.txt");
    }

    void logTransaction(const string &type, double amount) const {
        time_t now = time(0);
        string dt = ctime(&now);
        string filename = username + "_history.txt";

        ofstream logFile(filename, ios::app);
        logFile << type << " of ₹" << amount << " on " << dt;
        logFile.close();
    }
};

int main() {
    BankAccount user;
    int choice;
    bool loggedIn = false;

    do {
        cout << "\n======= SMART BANKING SYSTEM =======\n";
        cout << "1. Create Account\n";
        cout << "2. Login\n";
        cout << "3. Deposit\n";
        cout << "4. Withdraw\n";
        cout << "5. View Balance\n";
        cout << "6. Transaction History\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: user.createAccount(); break;
            case 2: loggedIn = user.login(); break;
            case 3: if (loggedIn) user.deposit(); else cout << "Please login first.\n"; break;
            case 4: if (loggedIn) user.withdraw(); else cout << "Please login first.\n"; break;
            case 5: if (loggedIn) user.viewBalance(); else cout << "Please login first.\n"; break;
            case 6: if (loggedIn) user.transactionHistory(); else cout << "Please login first.\n"; break;
            case 7: cout << "Exiting system...\n"; break;
            default: cout << "Invalid option. Try again.\n";
        }
    } while (choice != 7);

    return 0;
}
