#include "hospital.h"

int main() {
    Hospital hospital;
    int choice;
    while (true) {
        cout << "\n=== Hospital Management System ===\n";
        cout << "1. Admit Patient\n";
        cout << "2. Consult Next Patient\n";
        cout << "3. Search Patient by ID\n";
        cout << "4. Show All Patients\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            string name; int age; int em;
            cout << "Enter name: "; cin >> name;
            cout << "Enter age: "; cin >> age;
            cout << "Emergency? (1=Yes, 0=No): "; cin >> em;
            if (em == 1) {
                int lvl; 
                cout << "Enter emergency level (1-10): "; cin >> lvl;
                hospital.admitPatient(name, age, true, lvl);
            } else {
                hospital.admitPatient(name, age, false);
            }
        } 
        else if (choice == 2) {
            hospital.consultPatient();
        }
        else if (choice == 3) {
            int id; cout << "Enter Patient ID: "; cin >> id;
            hospital.searchPatient(id);
        }
        else if (choice == 4) {
            hospital.showAllPatients();
        }
        else if (choice == 0) {
            cout << "Exiting...\n"; break;
        }
        else {
            cout << "Invalid choice!\n";
        }
    }
    return 0;
}