#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
using namespace std;

struct Contact {
    string name;
    string phone;
    string email;
    string address;
};

vector<Contact> contacts;

const string FILE_NAME = "contacts.txt";

// Save contacts to file
void saveContacts() {
    ofstream file(FILE_NAME);

    for (const Contact& c : contacts) {
        file << c.name << '\n';
        file << c.phone << '\n';
        file << c.email << '\n';
        file << c.address << '\n';
    }

    file.close();
}

// Load contacts from file
void loadContacts() {
    ifstream file(FILE_NAME);
    Contact c;

    while (getline(file, c.name) &&
           getline(file, c.phone) &&
           getline(file, c.email) &&
           getline(file, c.address)) {
        contacts.push_back(c);
    }

    file.close();
}

// Add a new contact
void addContact() {
    Contact c;

    cout << "\nEnter Name: ";
    getline(cin, c.name);

    cout << "Enter Phone: ";
    getline(cin, c.phone);

    cout << "Enter Email: ";
    getline(cin, c.email);

    cout << "Enter Address: ";
    getline(cin, c.address);

    contacts.push_back(c);
    saveContacts();

    cout << "\nContact added successfully!\n";
}

// Display all contacts
void displayContacts() {
    if (contacts.empty()) {
        cout << "\nNo contacts found.\n";
        return;
    }

    cout << "\n========== CONTACT LIST ==========\n";

    for (int i = 0; i < contacts.size(); i++) {
        cout << "\nContact " << i + 1 << endl;
        cout << "Name: " << contacts[i].name << endl;
        cout << "Phone: " << contacts[i].phone << endl;
        cout << "Email: " << contacts[i].email << endl;
        cout << "Address: " << contacts[i].address << endl;
        cout << "--------------------------------\n";
    }
}

// Search contact
void searchContact() {
    string key;
    cout << "\nEnter name or phone to search: ";
    getline(cin, key);

    bool found = false;

    for (const Contact& c : contacts) {
        if (c.name.find(key) != string::npos ||
            c.phone.find(key) != string::npos) {

            cout << "\nContact Found!\n";
            cout << "Name: " << c.name << endl;
            cout << "Phone: " << c.phone << endl;
            cout << "Email: " << c.email << endl;
            cout << "Address: " << c.address << endl;

            found = true;
        }
    }

    if (!found) {
        cout << "\nContact not found.\n";
    }
}

// Edit contact
void editContact() {
    string phone;
    cout << "\nEnter phone number of contact to edit: ";
    getline(cin, phone);

    for (Contact& c : contacts) {
        if (c.phone == phone) {
            cout << "\nEnter new Name: ";
            getline(cin, c.name);

            cout << "Enter new Phone: ";
            getline(cin, c.phone);

            cout << "Enter new Email: ";
            getline(cin, c.email);

            cout << "Enter new Address: ";
            getline(cin, c.address);

            saveContacts();
            cout << "\nContact updated successfully!\n";
            return;
        }
    }

    cout << "\nContact not found.\n";
}

// Delete contact
void deleteContact() {
    string phone;
    cout << "\nEnter phone number of contact to delete: ";
    getline(cin, phone);

    for (int i = 0; i < contacts.size(); i++) {
        if (contacts[i].phone == phone) {
            contacts.erase(contacts.begin() + i);
            saveContacts();

            cout << "\nContact deleted successfully!\n";
            return;
        }
    }

    cout << "\nContact not found.\n";
}

// Main menu
int main() {
    loadContacts();

    int choice;

    do {
        cout << "\n===== CONTACT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Contact\n";
        cout << "2. Display All Contacts\n";
        cout << "3. Search Contact\n";
        cout << "4. Edit Contact\n";
        cout << "5. Delete Contact\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\nInvalid input! Please enter a number.\n";
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                addContact();
                break;

            case 2:
                displayContacts();
                break;

            case 3:
                searchContact();
                break;

            case 4:
                editContact();
                break;

            case 5:
                deleteContact();
                break;

            case 6:
                saveContacts();
                cout << "\nContacts saved. Thank you!\n";
                break;

            default:
                cout << "\nInvalid choice! Please try again.\n";
        }

    } while (choice != 6);

    return 0;
}
