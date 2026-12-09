
#include "hospital.h"
using namespace std;

// Emergency module
void Hospital::emergencyMenu() {
    int choice;

    do {
        cout << "\n===== EMERGENCY MODULE =====\n";
        cout << "1. Add Normal Patient\n";
        cout << "2. Add Emergency Patient\n";
        cout << "3. Process Next Patient\n";
        cout << "4. Back to Main Menu\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1 || choice == 2) {
            int id;
            cout << "Enter Patient ID: ";
            cin >> id;

            Node* p = findPatient(id);
            if (p == nullptr) {
                cout << "Patient not found. Register first.\n";
                continue;
            }
            // Check whether patient is already waiting
            bool exists = false;
            queue<int> q = waitingQueue;
            while (!q.empty()) {
                if (q.front() == id)
                    exists = true;

                q.pop();
            }
            priority_queue<pair<int, int>> eq = emergencyQueue;
            while (!eq.empty()) {
                if (eq.top().second == id)
                    exists = true;

                eq.pop();
            }

            if (exists) {
                cout << "Patient is already in a queue.\n";
                continue;
            }

            if (choice == 1) {
                waitingQueue.push(id);
                p->data.status = "Waiting";
                cout << "Added to normal queue.\n";
            } else {
                int severity;

                cout << "Severity (1-5, 5 = Critical): ";
                cin >> severity;
                if (severity < 1 || severity > 5) {
                    cout << "Invalid severity!\n";
                    continue;
                }

                emergencyQueue.push({severity, id});
                p->data.status = "Emergency";

                cout << "Emergency case added.\n";
            }

            savePatients();
        }
        else if (choice == 3) {
            int id = -1;

            // Emergency patients get priority
            if (!emergencyQueue.empty()) {
                id = emergencyQueue.top().second;
                emergencyQueue.pop();
            }
            else if (!waitingQueue.empty()) {
                id = waitingQueue.front();
                waitingQueue.pop();
            }

            if (id == -1) {
                cout << "No patients waiting.\n";
            } else {
                Node* p = findPatient(id);

                if (p != nullptr) {
                    p->data.status = "Processed";

                    savePatients();
                    activityStack.push("Processed: " + p->data.name);

                    cout << "Patient processed: "
                         << p->data.name << "\n";
                }
            }
        }
        else if (choice != 4) {
            cout << "Invalid choice!\n";
        }

    } while (choice != 4);
}
