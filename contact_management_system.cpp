#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <limits>
using namespace std;

struct Contact {
    string name;
    string phone;
    string email;
};

const string DATA_FILE = "contacts.txt";
vector<Contact> contacts;

void saveContacts() {
    ofstream file(DATA_FILE);
    for (const Contact& c : contacts)
        file << c.name << '|' << c.phone << '|' << c.email << '\n';
}

void loadContacts() {
    ifstream file(DATA_FILE);
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string name, phone, email;
        if (getline(ss, name, '|') && getline(ss, phone, '|') && getline(ss, email))
            contacts.push_back({name, phone, email});
    }
}

bool validPhone(const string& phone) {
    if (phone.size() != 10) return false;
    for (char ch : phone) if (ch < '0' || ch > '9') return false;
    return true;
}

bool phoneExists(const string& phone) {
    for (const Contact& c : contacts) if (c.phone == phone) return true;
    return false;
}

void sortContacts() {
    sort(contacts.begin(), contacts.end(), [](const Contact& a, const Contact& b) {
        return a.name < b.name;
    });
}

void addContact() {
    Contact c;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Name: ";
    getline(cin, c.name);
    if (c.name.empty() || c.name.find('|') != string::npos) {
        cout << "Name cannot be empty or contain '|'.\n"; return;
    }
    cout << "Phone (10 digits): ";
    getline(cin, c.phone);
    if (!validPhone(c.phone)) { cout << "Phone number must contain exactly 10 digits.\n"; return; }
    if (phoneExists(c.phone)) { cout << "This phone number is already saved.\n"; return; }
    cout << "Email: ";
    getline(cin, c.email);
    if (c.email.find('|') != string::npos) { cout << "Invalid email format.\n"; return; }
    contacts.push_back(c);
    sortContacts();
    saveContacts();
    cout << "Contact added and saved.\n";
}

void viewContacts() {
    sortContacts();
    if (contacts.empty()) { cout << "\nNo contacts saved.\n"; return; }
    cout << "\n" << left << "Name" << string(22, ' ') << "Phone       Email\n";
    cout << string(70, '-') << '\n';
    for (const Contact& c : contacts)
        cout << left << c.name.substr(0, 25) << string(c.name.size() < 25 ? 25 - c.name.size() : 0, ' ')
             << c.phone << "  " << c.email << '\n';
}

void searchContacts() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string key;
    cout << "Enter name or phone to search: ";
    getline(cin, key);
    bool found = false;
    for (const Contact& c : contacts) {
        if (c.name.find(key) != string::npos || c.phone.find(key) != string::npos) {
            cout << c.name << " | " << c.phone << " | " << c.email << '\n';
            found = true;
        }
    }
    if (!found) cout << "No matching contact found.\n";
}

void deleteContact() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string phone;
    cout << "Enter the 10-digit phone number of the contact to delete: ";
    getline(cin, phone);
    for (auto it = contacts.begin(); it != contacts.end(); ++it) {
        if (it->phone == phone) {
            cout << "Delete " << it->name << " (" << it->phone << ")? (y/n): ";
            char confirm;
            cin >> confirm;
            if (confirm == 'y' || confirm == 'Y') {
                contacts.erase(it);
                saveContacts();
                cout << "Contact deleted.\n";
            } else {
                cout << "Deletion cancelled.\n";
            }
            return;
        }
    }
    cout << "Contact not found.\n";
}

int main() {
    loadContacts();
    int choice;
    do {
        cout << "\n===== CONTACT MANAGEMENT SYSTEM =====\n"
             << "1. Add contact\n2. View all contacts\n3. Search contact\n"
             << "4. Delete contact\n0. Exit\nEnter choice: ";
        if (!(cin >> choice)) {
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Please enter a valid number.\n"; continue;
        }
        switch (choice) {
            case 1: addContact(); break;
            case 2: viewContacts(); break;
            case 3: searchContacts(); break;
            case 4: deleteContact(); break;
            case 0: saveContacts(); cout << "Contacts saved. Goodbye!\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 0);
    return 0;
}
