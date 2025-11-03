#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

#define MAX 50 // Maximum patients allowed in memory

// Patient class
class Patient {
public:
    int id;
    string name;
    int age;
    string disease;

    // Input function
    void input() {
        cout << "\nEnter Patient ID: ";
        cin >> id;
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Age: ";
        cin >> age;
        cin.ignore();
        cout << "Enter Disease: ";
        getline(cin, disease);
    }

    // Display function
    void display() const {
        cout << left << setw(10) << id
             << setw(20) << name
             << setw(10) << age
             << setw(20) << disease << endl;
    }
};

Patient patients[MAX];
int countPatients = 0;
string databaseFile = "patients.txt"; // acts as a local database

// Function to load data from file
void loadFromFile() {
    ifstream file(databaseFile);
    if (!file) return;

    countPatients = 0;
    while (file >> patients[countPatients].id) {
        file.ignore();
        getline(file, patients[countPatients].name);
        file >> patients[countPatients].age;
        file.ignore();
        getline(file, patients[countPatients].disease);
        countPatients++;
        if (countPatients >= MAX) break;
    }
    file.close();
}

// Function to save data to file
void saveToFile() {
    ofstream file(databaseFile);
    for (int i = 0; i < countPatients; i++) {
        file << patients[i].id << "\n"
             << patients[i].name << "\n"
             << patients[i].age << "\n"
             << patients[i].disease << "\n";
    }
    file.close();
}

// Add a new patient
void addPatient() {
    if (countPatients >= MAX) {
        cout << "\nDatabase Full! Cannot add more patients.\n";
        return;
    }

    Patient p;
    p.input();
    patients[countPatients++] = p;
    saveToFile(); // Save immediately after adding
    cout << "\n✅ Patient added successfully!\n";
}

// Display all patients
void displayPatients() {
    if (countPatients == 0) {
        cout << "\nNo patients to display!\n";
        return;
    }

    cout << "\n---- Patient Records ----\n";
    cout << left << setw(10) << "ID"
         << setw(20) << "Name"
         << setw(10) << "Age"
         << setw(20) << "Disease" << endl;
    cout << string(60, '-') << endl;

    for (int i = 0; i < countPatients; i++) {
        patients[i].display();
    }
}

// Search a patient by ID
void searchPatient() {
    int id;
    cout << "\nEnter Patient ID to search: ";
    cin >> id;

    bool found = false;
    for (int i = 0; i < countPatients; i++) {
        if (patients[i].id == id) {
            cout << "\n✅ Patient Found:\n";
            cout << "ID: " << patients[i].id << endl;
            cout << "Name: " << patients[i].name << endl;
            cout << "Age: " << patients[i].age << endl;
            cout << "Disease: " << patients[i].disease << endl;
            found = true;
            break;
        }
    }

    if (!found)
        cout << "\n❌ Patient not found!\n";
}

// Main menu
int main() {
    int choice;
    loadFromFile(); // Load existing records from file

    do {
        cout << "\n====== Digital HOSPITAL MANAGEMENT  =====\n";
        cout << "1. Add Patient\n";
        cout << "2. Display All Patients\n";
        cout << "3. Search Patient by ID\n";
        cout << "4. Exit\n";
        cout << "======================================\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                addPatient();
                break;
            case 2:
                displayPatients();
                break;
            case 3:
                searchPatient();
                break;
            case 4:
                cout << "\n💾 Saving data and exiting...\n";
                saveToFile();
                break;
            default:
                cout << "\n⚠ Invalid choice! Try again.\n";
        }
    } while (choice != 4);

    return 0;
}