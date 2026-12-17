#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <iomanip>
using namespace std;

class Transaction {
public:
    string type;      // Deposit, Withdraw, Transfer In, Transfer Out
    double amount;
    double balanceAfter;
    string time;

    Transaction(string t, double a, double b) : type(t), amount(a), balanceAfter(b) {
        time_t now = ::time(nullptr);
        char buf[30];
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
        time = buf;
    }
};

class Account {
    int accountNo;
    double balance;
    vector<Transaction> history;
public:
    Account(int no, double initial = 0) : accountNo(no), balance(initial) {
        if (initial > 0) history.emplace_back("Opening Deposit", initial, balance);
    }
    int getNo() const { return accountNo; }
    double getBalance() const { return balance; }

    bool deposit(double amt) {
        if (amt <= 0) return false;
        balance += amt;
        history.emplace_back("Deposit", amt, balance);
        return true;
    }
    bool withdraw(double amt) {
        if (amt <= 0 || amt > balance) return false;
        balance -= amt;
        history.emplace_back("Withdraw", amt, balance);
        return true;
    }
    bool transferOut(Account &to, double amt) {
        if (amt <= 0 || amt > balance) return false;
        balance -= amt;
        history.emplace_back("Transfer Out to #" + to_string(to.accountNo), amt, balance);
        to.balance += amt;
        to.history.emplace_back("Transfer In from #" + to_string(accountNo), amt, to.balance);
        return true;
    }
    void showTransactions(int last = 5) const {
        cout << "\nRecent Transactions (Account #" << accountNo << ")\n";
        cout << string(75, '-') << "\n";
        if (history.empty()) { cout << "Koi transaction nahi.\n"; return; }
        int start = history.size() > (size_t)last ? history.size() - last : 0;
        for (size_t i = start; i < history.size(); i++) {
            const Transaction &t = history[i];
            cout << t.time << " | " << left << setw(26) << t.type
                 << " | " << fixed << setprecision(2) << setw(10) << t.amount
                 << " | Bal: " << t.balanceAfter << "\n";
        }
    }
};

class Customer {
    int id;
    string name;
    vector<Account> accounts;
public:
    Customer(int i, string n) : id(i), name(n) {}
    int getId() const { return id; }
    string getName() const { return name; }
    void addAccount(int no, double initial) { accounts.emplace_back(no, initial); }
    vector<Account> &getAccounts() { return accounts; }
    void showInfo() const {
        cout << "\nCustomer: " << name << " (ID " << id << ")\n";
        for (auto &a : accounts)
            cout << "  Account #" << a.getNo() << "  Balance: " << fixed
                 << setprecision(2) << a.getBalance() << "\n";
    }
};

vector<Customer> customers;
int nextCustomerId = 1, nextAccountNo = 1001;

Customer *findCustomer(int id) {
    for (auto &c : customers) if (c.getId() == id) return &c;
    return nullptr;
}
Account *findAccount(int no) {
    for (auto &c : customers)
        for (auto &a : c.getAccounts()) if (a.getNo() == no) return &a;
    return nullptr;
}

int main() {
    int choice;
    do {
        cout << "\n===== Banking System =====\n"
             << "1. Create Customer\n2. Open Account\n3. Deposit\n4. Withdraw\n"
             << "5. Transfer\n6. View Account Info\n7. Transaction History\n8. Exit\nChoice: ";
        cin >> choice;
        if (!cin) {
            if (cin.eof()) break;
            cin.clear(); cin.ignore(10000, '\n');
            cout << "Please number enter karo!\n";
            choice = 0; continue;
        }

        if (choice == 1) {
            string name;
            cout << "Customer name: ";
            cin >> ws; getline(cin, name);
            customers.emplace_back(nextCustomerId, name);
            cout << "Customer created. ID = " << nextCustomerId++ << "\n";
        } else if (choice == 2) {
            int id; double init;
            cout << "Customer ID: "; cin >> id;
            Customer *c = findCustomer(id);
            if (!c) { cout << "Customer nahi mila!\n"; continue; }
            cout << "Initial deposit: "; cin >> init;
            if (init < 0) { cout << "Invalid amount!\n"; continue; }
            c->addAccount(nextAccountNo, init);
            cout << "Account opened. Account No = " << nextAccountNo++ << "\n";
        } else if (choice == 3 || choice == 4) {
            int no; double amt;
            cout << "Account No: "; cin >> no;
            Account *a = findAccount(no);
            if (!a) { cout << "Account nahi mila!\n"; continue; }
            cout << "Amount: "; cin >> amt;
            bool ok = (choice == 3) ? a->deposit(amt) : a->withdraw(amt);
            cout << (ok ? "Success! New balance: " : "Failed (invalid amount / insufficient balance). Balance: ")
                 << fixed << setprecision(2) << a->getBalance() << "\n";
        } else if (choice == 5) {
            int from, to; double amt;
            cout << "From Account: "; cin >> from;
            cout << "To Account: "; cin >> to;
            cout << "Amount: "; cin >> amt;
            Account *a = findAccount(from), *b = findAccount(to);
            if (!a || !b || from == to) { cout << "Invalid account(s)!\n"; continue; }
            cout << (a->transferOut(*b, amt) ? "Transfer successful!\n" : "Transfer failed (insufficient balance / invalid amount).\n");
        } else if (choice == 6) {
            int id;
            cout << "Customer ID: "; cin >> id;
            Customer *c = findCustomer(id);
            if (c) c->showInfo(); else cout << "Customer nahi mila!\n";
        } else if (choice == 7) {
            int no;
            cout << "Account No: "; cin >> no;
            Account *a = findAccount(no);
            if (a) a->showTransactions(); else cout << "Account nahi mila!\n";
        } else if (choice != 8) cout << "Invalid choice!\n";
    } while (choice != 8);
    cout << "Thank you!\n";
    return 0;
}
