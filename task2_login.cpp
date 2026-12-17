
#include <iostream>
#include <fstream>
#include <string>
#include <functional>
#include <cctype>
#include <direct.h>

using namespace std;

const string DIR = "users";

bool fileExists(const string &path) {
    ifstream file(path);
    return file.good();
}

// Simple password hash (educational use only)
string hashPassword(const string &pw) {
    size_t h = hash<string>{}(pw + "CodeAlpha_salt");
    return to_string(h);
}

bool validUsername(const string &u) {
    if (u.size() < 3 || u.size() > 20)
        return false;

    for (unsigned char c : u) {
        if (!isalnum(c) && c != '_')
            return false;
    }

    return true;
}

void registerUser() {
    string user, pass;

    cout << "\n--- Registration ---\n";
    cout << "Username: ";
    cin >> user;

    if (!validUsername(user)) {
        cout << "Error: Invalid username!\n";
        return;
    }

    string path = DIR + "/" + user + ".txt";

    if (fileExists(path)) {
        cout << "Error: Username already exists!\n";
        return;
    }

    cout << "Password (minimum 6 characters): ";
    cin >> pass;

    if (pass.size() < 6) {
        cout << "Error: Password is too short!\n";
        return;
    }

    ofstream out(path);

    if (!out) {
        cout << "Error: Cannot create user file!\n";
        return;
    }

    out << user << "\n";
    out << hashPassword(pass) << "\n";

    out.close();

    cout << "Success: Registration complete!\n";
}

void loginUser() {
    string user, pass;

    cout << "\n--- Login ---\n";
    cout << "Username: ";
    cin >> user;

    cout << "Password: ";
    cin >> pass;

    if (!validUsername(user)) {
        cout << "Error: Invalid credentials!\n";
        return;
    }

    string path = DIR + "/" + user + ".txt";

    ifstream in(path);

    if (!in) {
        cout << "Error: User not found!\n";
        return;
    }

    string storedUser, storedHash;

    getline(in, storedUser);
    getline(in, storedHash);

    in.close();

    if (storedUser == user &&
        storedHash == hashPassword(pass)) {

        cout << "Success: Login successful!\n";
        cout << "Welcome, " << user << "!\n";

    } else {
        cout << "Error: Incorrect password!\n";
    }
}

int main() {

    // Create users folder
    _mkdir(DIR.c_str());

    int choice;

    do {
        cout << "\n===== Login System =====\n";
        cout << "1. Register\n";
        cout << "2. Login\n";
        cout << "3. Exit\n";
        cout << "Choice: ";

        cin >> choice;

        if (!cin) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Please enter a number!\n";
            continue;
        }

        switch (choice) {

            case 1:
                registerUser();
                break;

            case 2:
                loginUser();
                break;

            case 3:
                cout << "Goodbye!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 3);

    return 0;
}
