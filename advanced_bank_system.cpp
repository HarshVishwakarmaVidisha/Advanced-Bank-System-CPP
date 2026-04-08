#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>   // for string conversion
using namespace std;

class Account {
private:
    int accNo;
    string name;
    string password;
    double balance;
    vector<string> history;

    string numToStr(double num) {
        stringstream ss;
        ss << num;
        return ss.str();
    }

public:
    void createAccount() {
        cout << "\nEnter Account Number: ";
        cin >> accNo;
        cout << "Enter Name: ";
        cin >> name;
        cout << "Set Password: ";
        cin >> password;
        cout << "Enter Initial Balance: ";
        cin >> balance;

        history.push_back("Account Created: " + numToStr(balance));
    }

    int getAccNo() { return accNo; }

    bool login(int acc, string pass) {
        return (accNo == acc && password == pass);
    }

    void deposit() {
        double amt;
        cout << "Enter amount: ";
        cin >> amt;
        balance += amt;
        history.push_back("Deposited: " + numToStr(amt));
        cout << "Deposit successful!\n";
    }

    void withdraw() {
        double amt;
        cout << "Enter amount: ";
        cin >> amt;
        if (amt > balance) {
            cout << "Insufficient balance!\n";
        }
        else {
            balance -= amt;
            history.push_back("Withdrawn: " + numToStr(amt));
            cout << "Withdrawal successful!\n";
        }
    }

    void showBalance() {
        cout << "Current Balance: " << balance << endl;
    }

    void showHistory() {
        cout << "\n--- Transaction History ---\n";
        for (int i = 0; i < history.size(); i++) {
            cout << history[i] << endl;
        }
    }

    void display() {
        cout << "AccNo: " << accNo << " | Name: " << name << " | Balance: " << balance << endl;
    }

    void save(ofstream& file) {
        file << accNo << " " << name << " " << password << " " << balance << " " << history.size() << endl;
        for (int i = 0; i < history.size(); i++) {
            file << history[i] << endl;
        }
    }

    void load(ifstream& file) {
        int size;
        file >> accNo >> name >> password >> balance >> size;
        file.ignore(); // FIX for getline

        history.clear();
        for (int i = 0; i < size; i++) {
            string h;
            getline(file, h);
            history.push_back(h);
        }
    }
};

vector<Account> accounts;

void loadData() {
    ifstream file("data.txt");
    if (!file) return;

    while (true) {
        Account a;
        a.load(file);
        if (!file) break;
        accounts.push_back(a);
    }
    file.close();
}

void saveData() {
    ofstream file("data.txt");
    for (int i = 0; i < accounts.size(); i++) {
        accounts[i].save(file);
    }
    file.close();
}

int findAcc(int accNo) {
    for (int i = 0; i < accounts.size(); i++) {
        if (accounts[i].getAccNo() == accNo)
            return i;
    }
    return -1;
}

int main() {
    loadData();
    int choice;

    do {
        cout << "\n========= BANK SYSTEM =========\n";
        cout << "1. Create Account\n";
        cout << "2. Login\n";
        cout << "3. Show All Accounts\n";
        cout << "4. Delete Account\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            Account a;
            a.createAccount();
            accounts.push_back(a);
            saveData();
            cout << "Account Created!\n";
        }

        else if (choice == 2) {
            int acc;
            string pass;

            cout << "Enter AccNo: ";
            cin >> acc;
            cout << "Enter Password: ";
            cin >> pass;

            int i = findAcc(acc);

            if (i != -1 && accounts[i].login(acc, pass)) {
                int ch;
                do {
                    cout << "\n--- USER MENU ---\n";
                    cout << "1. Deposit\n";
                    cout << "2. Withdraw\n";
                    cout << "3. Balance\n";
                    cout << "4. Transaction History\n";
                    cout << "5. Logout\n";
                    cout << "Enter choice: ";
                    cin >> ch;

                    switch (ch) {
                    case 1: accounts[i].deposit(); break;
                    case 2: accounts[i].withdraw(); break;
                    case 3: accounts[i].showBalance(); break;
                    case 4: accounts[i].showHistory(); break;
                    case 5: cout << "Logout\n"; break;
                    default: cout << "Invalid\n";
                    }

                } while (ch != 5);

                saveData();
            }
            else {
                cout << "Invalid Login!\n";
            }
        }

        else if (choice == 3) {
            for (int i = 0; i < accounts.size(); i++) {
                accounts[i].display();
            }
        }

        else if (choice == 4) {
            int acc;
            cout << "Enter AccNo to delete: ";
            cin >> acc;

            int i = findAcc(acc);
            if (i != -1) {
                accounts.erase(accounts.begin() + i);
                saveData();
                cout << "Account Deleted!\n";
            }
            else {
                cout << "Not Found!\n";
            }
        }

    } while (choice != 5);

    return 0;
}