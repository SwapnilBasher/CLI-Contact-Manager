#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// -------------------------------
// Contact Class
// -------------------------------
class Contact {
private:
    string name;
    string phone;
    string email;

public:
    Contact() {}

    Contact(string n, string p, string e)
        : name(n), phone(p), email(e) {}

    // Getters
    string getName() const { return name; }
    string getPhone() const { return phone; }
    string getEmail() const { return email; }

    // File output format
    string toFile() const {
        return name + " " + phone + " " + email;
    }

    // Display
    void display() const {
        cout << "Name: " << name
             << ", Phone: " << phone
             << ", Email: " << email << "\n";
    }
};

// -------------------------------
// Contact Manager Class
// -------------------------------
class ContactManager {
private:
    vector<Contact> contacts;

public:
    // Load contacts from file
    void load() {
        ifstream file("contacts.txt");
        if (!file) return;

        string name, phone, email;
        while (file >> name >> phone >> email) {
            contacts.emplace_back(name, phone, email);
        }
    }

    // Save to file
    void save() {
        ofstream file("contacts.txt");
        for (auto &c : contacts) {
            file << c.toFile() << "\n";
        }
    }

    // Add new contact
    void addContact() {
        string name, phone, email;
        cout << "Enter name: ";
        cin >> name;
        cout << "Enter phone: ";
        cin >> phone;
        cout << "Enter email: ";
        cin >> email;

        contacts.emplace_back(name, phone, email);
        cout << "Contact added!\n\n";
    }

    // View all
    void viewContacts() {
        if (contacts.empty()) {
            cout << "No contacts available.\n\n";
            return;
        }

        cout << "\n--- All Contacts ---\n";
        for (auto &c : contacts) c.display();
        cout << "\n";
    }

    // Search by name
    void searchContact() {
        string name;
        cout << "Enter name to search: ";
        cin >> name;

        bool found = false;

        for (auto &c : contacts) {
            if (c.getName() == name) {
                cout << "\nContact Found:\n";
                c.display();
                cout << "\n";
                found = true;
                break;
            }
        }

        if (!found) cout << "Contact not found.\n\n";
    }

    // Delete by name
    void deleteContact() {
        string name;
        cout << "Enter name to delete: ";
        cin >> name;

        auto it = remove_if(contacts.begin(), contacts.end(),
            [&](const Contact &c) { return c.getName() == name; });

        if (it != contacts.end()) {
            contacts.erase(it, contacts.end());
            cout << "Contact deleted!\n\n";
        } else {
            cout << "Contact not found.\n\n";
        }
    }
};

// -------------------------------
// Main
// -------------------------------
int main() {
    ContactManager manager;
    manager.load();

    int choice;

    while (true) {
        cout << "1. Add Contact\n";
        cout << "2. View All Contacts\n";
        cout << "3. Search Contact\n";
        cout << "4. Delete Contact\n";
        cout << "5. Save & Exit\n";
        cout << "Choose option: ";
        cin >> choice;

        switch (choice) {
            case 1: manager.addContact(); break;
            case 2: manager.viewContacts(); break;
            case 3: manager.searchContact(); break;
            case 4: manager.deleteContact(); break;
            case 5:
                manager.save();
                cout << "Contacts saved. Exiting...\n";
                return 0;
            default:
                cout << "Invalid option!\n\n";
        }
    }
}

