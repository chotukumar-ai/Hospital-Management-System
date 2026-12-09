
#include "hospital.h"
#include <fstream>
#include <iomanip>
#include <limits>
#include <string>
using namespace std;

Hospital::Hospital() {
    head = NULL;
    loadPatients();
}

Hospital::~Hospital() {
    Node* temp = head;
    while (temp != NULL) {
        Node* nextNode = temp->next;
        delete temp;
        temp = nextNode;
    }
}
Hospital::Node* Hospital::findPatient(int id) {
    Node* temp = head;
    while (temp != NULL) {
        if (temp->data.id == id)
            return temp;
        temp = temp->next;
    }
    return NULL;
}
void Hospital::loadPatients() {
    ifstream file("patients.dat");
    if (!file.is_open())
        return;
    Patient p;
    while (file >> p.id) {
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        if (!getline(file, p.name)) break;
        if (!(file >> p.age)) break;
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        if (!getline(file, p.gender)) break;
        if (!getline(file, p.disease)) break;
        if (!getline(file, p.status)) break;

        Node* newNode = new Node;
        newNode->data = p;
        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
        } else {
            Node* temp = head;
            while (temp->next != NULL)
                temp = temp->next;
            temp->next = newNode;
        }
    }
    file.close();
}
void Hospital::savePatients() {
    ofstream file("patients.dat");
    Node* temp = head;

    while (temp != NULL) {
        file << temp->data.id << '\n';
        file << temp->data.name << '\n';
        file << temp->data.age << '\n';
        file << temp->data.gender << '\n';
        file << temp->data.disease << '\n';
        file << temp->data.status << '\n';
        temp = temp->next;
    }
    file.close();
}

void Hospital::addPatient() {
    Patient p;

    cout << "\n============================================================\n";
    cout << "                    REGISTER PATIENT                        \n";
    cout << "============================================================\n";
    cout << "Enter Patient ID: ";

    if (!(cin >> p.id)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid Patient ID!\n";
        return;
    }

    if (findPatient(p.id) != NULL) {
        cout << "Patient ID already exists!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Patient Name: ";
    getline(cin, p.name);

    cout << "Enter Age: ";
    if (!(cin >> p.age) || p.age < 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid age!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter Gender: ";
    getline(cin, p.gender);

    cout << "Enter Disease / Injury: ";
    getline(cin, p.disease);

    p.status = "Waiting";

    Node* newNode = new Node;
    newNode->data = p;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        Node* temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    savePatients();
    activityStack.push("Patient " + to_string(p.id) + " registered");
    cout << "\nPatient registered successfully!\n";
}

void Hospital::displayPatients() {
    cout << "\n";
    cout << "================================================================================\n";
    cout << "                              PATIENT RECORDS                                   \n";
    cout << "================================================================================\n";

    cout << left
         << setw(8)  << "ID"
         << setw(22) << "Patient Name"
         << setw(8)  << "Age"
         << setw(13) << "Gender"
         << setw(20) << "Disease / Injury"
         << setw(18) << "Status" << '\n';

    cout << "--------------------------------------------------------------------------------\n";

    if (head == NULL) {
        cout << "No patient records found.\n";
        cout << "================================================================================\n";
        return;
    }

    int count = 0;
    Node* temp = head;

    while (temp != NULL) {
        cout << left
             << setw(8)  << temp->data.id
             << setw(22) << temp->data.name
             << setw(8)  << temp->data.age
             << setw(13) << temp->data.gender
             << setw(20) << temp->data.disease
             << setw(18) << temp->data.status << '\n';

        count++;
        temp = temp->next;
    }

    cout << "================================================================================\n";
    cout << "Total Patients: " << count << '\n';
    cout << "================================================================================\n";
}

void Hospital::searchPatient() {
    int id;
    cout << "\nEnter Patient ID to search: ";

    if (!(cin >> id)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid Patient ID!\n";
        return;
    }

    Node* patient = findPatient(id);
    if (patient == NULL) {
        cout << "Patient not found!\n";
        return;
    }

    cout << "\n============================================================\n";
    cout << "                     PATIENT DETAILS                        \n";
    cout << "============================================================\n";
    cout << "Patient ID       : " << patient->data.id << '\n';
    cout << "Name             : " << patient->data.name << '\n';
    cout << "Age              : " << patient->data.age << '\n';
    cout << "Gender           : " << patient->data.gender << '\n';
    cout << "Disease / Injury : " << patient->data.disease << '\n';
    cout << "Status           : " << patient->data.status << '\n';
    cout << "============================================================\n";
}

void Hospital::updatePatient() {
    int id;
    cout << "\nEnter Patient ID to update: ";

    if (!(cin >> id)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid Patient ID!\n";
        return;
    }

    Node* patient = findPatient(id);
    if (patient == NULL) {
        cout << "Patient not found!\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter New Patient Name: ";
    getline(cin, patient->data.name);

    cout << "Enter New Age: ";
    if (!(cin >> patient->data.age) || patient->data.age < 0) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid age! Update cancelled.\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Enter New Gender: ";
    getline(cin, patient->data.gender);

    cout << "Enter New Disease / Injury: ";
    getline(cin, patient->data.disease);

    savePatients();
    activityStack.push("Patient " + to_string(id) + " updated");
    cout << "Patient updated successfully!\n";
}

void Hospital::deletePatient() {
    int id;
    cout << "\nEnter Patient ID to delete: ";

    if (!(cin >> id)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid Patient ID!\n";
        return;
    }

    Node* temp = head;
    Node* previous = NULL;

    while (temp != NULL) {
        if (temp->data.id == id) {
            if (previous == NULL)
                head = temp->next;
            else
                previous->next = temp->next;

            delete temp;
            savePatients();
            activityStack.push("Patient " + to_string(id) + " deleted");
            cout << "Patient deleted successfully!\n";
            return;
        }

        previous = temp;
        temp = temp->next;
    }

    cout << "Patient not found!\n";
}

void Hospital::patientMenu() {
    int choice;

    do {
        cout << "\n============================================================\n";
        cout << "                       PATIENT MODULE                       \n";
        cout << "============================================================\n";
        cout << "   1. Add Patient\n";
        cout << "   2. Display Patients\n";
        cout << "   3. Search Patient\n";
        cout << "   4. Update Patient\n";
        cout << "   5. Delete Patient\n";
        cout << "   6. Back to Main Menu\n";
        cout << "============================================================\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1: addPatient(); break;
            case 2: displayPatients(); break;
            case 3: searchPatient(); break;
            case 4: updatePatient(); break;
            case 5: deletePatient(); break;
            case 6: cout << "Returning to Main Menu...\n"; break;
            default: cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 6);
}
