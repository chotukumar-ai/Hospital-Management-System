#include <iostream>
#include "hospital.h"
using namespace std;

int main() {
    Hospital hospital;
    int choice;

    do {
        cout << "\n";
        cout << "=============================================================================\n";
        cout << "                        HOSPITAL MANAGEMENT SYSTEM\n";
        cout << "=============================================================================\n";
        cout << "1. Patient Module\n";
        cout << "2. Emergency Module\n";
        cout << "3. Reports\n";
        cout << "4. Exit\n";
        cout << "=============================================================================\n";
        cout << "Enter your choice: ";

        cin >> choice;

        switch (choice) {
            case 1:
                hospital.patientMenu();
                break;

            case 2:
                hospital.emergencyMenu();
                break;

            case 3:
                hospital.reportsMenu();
                break;

            case 4:
                cout << "\nThank you for using Hospital Management System!\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 4);

    return 0;
}

