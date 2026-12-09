#include "hospital.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <algorithm>
using namespace std;

void Hospital::generateSummaryReport() {
    if (head == nullptr) {
        cout << "\nNo patient records available for report generation!\n";
        return;
    }

    int total = 0;
    int waiting = 0;
    int emergency = 0;
    int admitted = 0;
    int discharged = 0;
    int other = 0;

    int children = 0; // < 18
    int adults = 0;   // 18 - 59
    int seniors = 0;  // 60+

    int males = 0;
    int females = 0;
    int othersGender = 0;

    Node* c = head;
    while (c != nullptr) {
        total++;

        // Status breakdown
        if (c->data.status == "Waiting") waiting++;
        else if (c->data.status.find("Emergency") != string::npos) emergency++;
        else if (c->data.status == "Admitted" || c->data.status == "Stabilized") admitted++;
        else if (c->data.status == "Discharged") discharged++;
        else other++;

        // Age breakdown
        if (c->data.age < 18) children++;
        else if (c->data.age <= 59) adults++;
        else seniors++;

        // Gender breakdown
        string g = c->data.gender;
        transform(g.begin(), g.end(), g.begin(), ::tolower);
        if (g == "male" || g == "m") males++;
        else if (g == "female" || g == "f") females++;
        else othersGender++;

        c = c->next;
    }

    cout << "\n";
    cout << "====================================================\n";
    cout << "             HOSPITAL SUMMARY REPORT\n";
    cout << "====================================================\n";
    cout << left << setw(32) << "Total Registered Patients:" << total << "\n";
    cout << "----------------------------------------------------\n";
    cout << "PATIENT STATUS BREAKDOWN:\n";
    cout << "  - Waiting for Doctor    : " << waiting << "\n";
    cout << "  - Emergency Patients    : " << emergency << "\n";
    cout << "  - Admitted / In Ward    : " << admitted << "\n";
    cout << "  - Discharged            : " << discharged << "\n";
    if (other > 0)
        cout << "  - Other Status          : " << other << "\n";
    cout << "----------------------------------------------------\n";
    cout << "AGE DEMOGRAPHICS:\n";
    cout << "  - Pediatric (<18)       : " << children << "\n";
    cout << "  - Adults (18-59)        : " << adults << "\n";
    cout << "  - Senior Citizens (60+) : " << seniors << "\n";
    cout << "----------------------------------------------------\n";
    cout << "GENDER DISTRIBUTION:\n";
    cout << "  - Male                  : " << males << "\n";
    cout << "  - Female                : " << females << "\n";
    if (othersGender > 0)
        cout << "  - Other                 : " << othersGender << "\n";
    cout << "====================================================\n";
}

void Hospital::filterPatientsByStatus() {
    if (head == nullptr) {
        cout << "\nNo patient records found!\n";
        return;
    }

    cout << "\nSelect status to filter by:\n";
    cout << "1. Waiting\n";
    cout << "2. Emergency\n";
    cout << "3. Admitted / Stabilized\n";
    cout << "4. Discharged\n";
    cout << "Enter choice: ";
    int choice;
    cin >> choice;

    string targetStatus;
    bool isEmergencyCheck = false;
    bool isAdmittedCheck = false;

    switch (choice) {
        case 1: targetStatus = "Waiting"; break;
        case 2: isEmergencyCheck = true; break;
        case 3: isAdmittedCheck = true; break;
        case 4: targetStatus = "Discharged"; break;
        default:
            cout << "Invalid choice!\n";
            return;
    }

    cout << "\n";
    cout << "========================================================================================\n";
    cout << "                               FILTERED PATIENT LIST\n";
    cout << "========================================================================================\n";
    cout << left << setw(8) << "ID" << setw(22) << "Patient Name"
         << setw(8) << "Age" << setw(12) << "Gender"
         << setw(22) << "Disease" << "Status\n";
    cout << "----------------------------------------------------------------------------------------\n";

    Node* c = head;
    int count = 0;
    while (c != nullptr) {
        bool match = false;
        if (isEmergencyCheck && c->data.status.find("Emergency") != string::npos) match = true;
        else if (isAdmittedCheck && (c->data.status == "Admitted" || c->data.status == "Stabilized")) match = true;
        else if (!isEmergencyCheck && !isAdmittedCheck && c->data.status == targetStatus) match = true;

        if (match) {
            cout << left << setw(8) << c->data.id
                 << setw(22) << c->data.name
                 << setw(8) << c->data.age
                 << setw(12) << c->data.gender
                 << setw(22) << c->data.disease
                 << c->data.status << '\n';
            count++;
        }
        c = c->next;
    }

    cout << "========================================================================================\n";
    cout << "Total Matching Records: " << count << '\n';
}

void Hospital::filterPatientsByDisease() {
    if (head == nullptr) {
        cout << "\nNo patient records found!\n";
        return;
    }

    cin.ignore();
    cout << "\nEnter Disease or keyword to search: ";
    string query;
    getline(cin, query);

    string queryLower = query;
    transform(queryLower.begin(), queryLower.end(), queryLower.begin(), ::tolower);

    cout << "\n";
    cout << "========================================================================================\n";
    cout << "                         PATIENTS WITH DISEASE: " << query << "\n";
    cout << "========================================================================================\n";
    cout << left << setw(8) << "ID" << setw(22) << "Patient Name"
         << setw(8) << "Age" << setw(12) << "Gender"
         << setw(22) << "Disease" << "Status\n";
    cout << "----------------------------------------------------------------------------------------\n";

    Node* c = head;
    int count = 0;
    while (c != nullptr) {
        string disLower = c->data.disease;
        transform(disLower.begin(), disLower.end(), disLower.begin(), ::tolower);

        if (disLower.find(queryLower) != string::npos) {
            cout << left << setw(8) << c->data.id
                 << setw(22) << c->data.name
                 << setw(8) << c->data.age
                 << setw(12) << c->data.gender
                 << setw(22) << c->data.disease
                 << c->data.status << '\n';
            count++;
        }
        c = c->next;
    }

    cout << "========================================================================================\n";
    cout << "Total Matching Patients: " << count << '\n';
}

void Hospital::reportsMenu() {
    int choice;
    do {
        cout << "\n========================================\n"
             << "             REPORTS MODULE\n"
             << "========================================\n"
             << "1. Hospital Summary Statistics\n"
             << "2. Filter Patients by Status\n"
             << "3. Patient Search by Disease\n"
             << "4. Back to Main Menu\n"
             << "========================================\n"
             << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: generateSummaryReport(); break;
            case 2: filterPatientsByStatus(); break;
            case 3: filterPatientsByDisease(); break;
            case 4: cout << "Returning to Main Menu...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 4);
}
