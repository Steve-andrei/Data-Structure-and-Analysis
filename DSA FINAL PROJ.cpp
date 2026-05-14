#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// ─────────────────────────────────────────
//  Data Structure
// ─────────────────────────────────────────
struct Contact {
    string name;
    string phone;
    string email;
};

vector<Contact> contacts;
const string FILE_NAME = "contacts.txt";

// ─────────────────────────────────────────
//  File Handling
// ─────────────────────────────────────────

void saveToFile() {
    ofstream file(FILE_NAME);
    for (int i = 0; i < (int)contacts.size(); i++) {
        file << contacts[i].name  << "|"
             << contacts[i].phone << "|"
             << contacts[i].email << "\n";
    }
    file.close();
}

void loadFromFile() {
    ifstream file(FILE_NAME);
    if (!file.is_open()) return;

    contacts.clear();
    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        Contact c;
        size_t pos1 = line.find('|');
        size_t pos2 = line.rfind('|');

        if (pos1 == string::npos || pos1 == pos2) continue;

        c.name  = line.substr(0, pos1);
        c.phone = line.substr(pos1 + 1, pos2 - pos1 - 1);
        c.email = line.substr(pos2 + 1);
        contacts.push_back(c);
    }
    file.close();
}

// ─────────────────────────────────────────
//  Alphabetical Sorting
// ─────────────────────────────────────────

bool compareNames(const Contact& a, const Contact& b) {
    string nameA = a.name;
    string nameB = b.name;
    transform(nameA.begin(), nameA.end(), nameA.begin(), ::tolower);
    transform(nameB.begin(), nameB.end(), nameB.begin(), ::tolower);
    return nameA < nameB;
}

void sortContacts() {
    sort(contacts.begin(), contacts.end(), compareNames);
}

// ─────────────────────────────────────────
//  Functions
// ─────────────────────────────────────────

void displayMenu() {
    cout << "\n===========================\n";
    cout << "       CONTACT BOOK\n";
    cout << "===========================\n";
    cout << "[1] Add Contact\n";
    cout << "[2] View All Contacts\n";
    cout << "[3] Search Contact\n";
    cout << "[4] Delete Contact\n";
    cout << "[5] Exit\n";
    cout << "===========================\n";
    cout << "Choose: ";
}

void addContact() {
    Contact c;

    cout << "\n-- Add Contact --\n";
    cout << "Name  : "; getline(cin, c.name);
    cout << "Phone : "; getline(cin, c.phone);
    cout << "Email : "; getline(cin, c.email);

    if (c.name.empty() || c.phone.empty() || c.email.empty()) {
        cout << "[!] All fields are required.\n";
        return;
    }

    for (int i = 0; i < (int)contacts.size(); i++) {
        if (contacts[i].name == c.name) {
            cout << "[!] Contact \"" << c.name << "\" already exists.\n";
            return;
        }
    }

    contacts.push_back(c);
    sortContacts();      // sort alphabetically after adding
    saveToFile();        // save to file after adding
    cout << "[+] Contact added and saved successfully.\n";
}

void viewContacts() {
    cout << "\n-- All Contacts (" << contacts.size() << ") --\n";

    if (contacts.empty()) {
        cout << "No contacts saved.\n";
        return;
    }

    for (int i = 0; i < (int)contacts.size(); i++) {
        cout << "\n[" << i + 1 << "] Name  : " << contacts[i].name
             << "\n    Phone : " << contacts[i].phone
             << "\n    Email : " << contacts[i].email << "\n";
    }
}

void searchContact() {
    cout << "\n-- Search Contact --\n";
    cout << "Enter name or phone: ";
    string term;
    getline(cin, term);

    bool found = false;
    for (int i = 0; i < (int)contacts.size(); i++) {
        if (contacts[i].name == term || contacts[i].phone == term) {
            cout << "\nFound:\n";
            cout << "  Name  : " << contacts[i].name << "\n";
            cout << "  Phone : " << contacts[i].phone << "\n";
            cout << "  Email : " << contacts[i].email << "\n";
            found = true;
        }
    }

    if (!found) {
        cout << "[!] No contact found matching \"" << term << "\".\n";
    }
}

void deleteContact() {
    if (contacts.empty()) {
        cout << "\n[!] No contacts to delete.\n";
        return;
    }

    viewContacts();

    cout << "\nEnter number to delete (0 to cancel): ";
    int choice;
    cin >> choice;
    cin.ignore();

    if (choice == 0) {
        cout << "Cancelled.\n";
        return;
    }

    if (choice < 1 || choice > (int)contacts.size()) {
        cout << "[!] Invalid number.\n";
        return;
    }

    string deletedName = contacts[choice - 1].name;

    cout << "Delete \"" << deletedName << "\"? (y/n): ";
    char confirm;
    cin >> confirm;
    cin.ignore();

    if (confirm == 'y' || confirm == 'Y') {
        contacts.erase(contacts.begin() + (choice - 1));
        saveToFile();    // save to file after deleting
        cout << "[-] \"" << deletedName << "\" deleted and file updated.\n";
    } else {
        cout << "Cancelled.\n";
    }
}

// ─────────────────────────────────────────
//  Main
// ─────────────────────────────────────────

int main() {
    loadFromFile();
    cout << "\n  Loaded " << contacts.size() << " contact(s) from file.\n";

    int choice;

    while (true) {
        displayMenu();
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: addContact();    break;
            case 2: viewContacts();  break;
            case 3: searchContact(); break;
            case 4: deleteContact(); break;
            case 5:
                cout << "\nGoodbye!\n";
                return 0;
            default:
                cout << "[!] Invalid option. Enter 1-5.\n";
        }
    }
}