#ifndef HOSPITAL_H
#define HOSPITAL_H

#include <iostream>
#include <string>
#include <stack>
#include <queue>
#include <limits>
using namespace std;

struct Patient {
    int id;
    string name;
    int age;
    string gender;
    string disease;
    string status;
};

class Hospital {
private:
    struct Node {
        Patient data;
        Node* next;
    };

    Node* head;

    Node* findPatient(int id);

    // File handling functions
    void loadPatients();
    void savePatients();

    // Data structures for emergency and activity tracking
    stack<string> activityStack;
    queue<int> waitingQueue;
    priority_queue<pair<int, int>> emergencyQueue;

public:
    Hospital();
    ~Hospital();

    // Patient Module
    void patientMenu();
    void addPatient();
    void displayPatients();
    void searchPatient();
    void updatePatient();
    void deletePatient();

    // Emergency Module
    void emergencyMenu();
    void addEmergencyPatient();
    void displayEmergencyPatients();
    void treatEmergencyPatient();

    // Reports Module
    void reportsMenu();
    void generateSummaryReport();
    void filterPatientsByStatus();
    void filterPatientsByDisease();
};

#endif
