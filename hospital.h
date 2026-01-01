#ifndef HOSPITAL_H
#define HOSPITAL_H

#include <bits/stdc++.h>
using namespace std;

struct Patient {
    int id;
    string name;
    int age;
    bool emergency;
    int emergencyLevel; 
};

// Comparator for emergency patients
struct PatientCompare {
    bool operator()(const Patient& a, const Patient& b) const {
        // Higher emergencyLevel = higher priority
        return a.emergencyLevel < b.emergencyLevel;
    }
};

class Hospital {
private:
    int varOcg = 1000; 
    queue<Patient> normalQueue;  
    priority_queue<Patient, vector<Patient>, PatientCompare> emergencyQueue; 
    unordered_map<int, Patient> hospitalRecords;  

public:
    // Admit new patient
    void admitPatient(string name, int age, bool emergency, int emergencyLevel=0) {
        Patient p;
        p.id = varOcg++;
        p.name = name;
        p.age = age;
        p.emergency = emergency;
        p.emergencyLevel = emergencyLevel;

        hospitalRecords[p.id] = p;

        if (emergency) {
            emergencyQueue.push(p);
            cout << "Emergency patient admitted! ID: " << p.id << " Name: " << p.name << "\n";
        } else {
            normalQueue.push(p);
            cout << "Normal patient admitted! ID: " << p.id << " Name: " << p.name << "\n";
        }
    }

    // Consult next patient
    void consultPatient() {
        if (!emergencyQueue.empty()) {
            Patient p = emergencyQueue.top();
            emergencyQueue.pop();
            cout << "Consulting Emergency Patient: " << p.name << " (ID: " << p.id << ")\n";
            hospitalRecords.erase(p.id);
        } else if (!normalQueue.empty()) {
            Patient p = normalQueue.front();
            normalQueue.pop();
            cout << "Consulting Normal Patient: " << p.name << " (ID: " << p.id << ")\n";
            hospitalRecords.erase(p.id);
        } else {
            cout << "No patients waiting!\n";
        }
    }

    // Search patient
    void searchPatient(int id) {
        if (hospitalRecords.find(id) != hospitalRecords.end()) {
            Patient p = hospitalRecords[id];
            cout << "Patient Found: " << p.name << " (ID: " << p.id << ", Age: " << p.age 
                 << ", Emergency: " << (p.emergency ? "Yes" : "No") << ")\n";
        } else {
            cout << "Patient with ID " << id << " not found!\n";
        }
    }

    // Show all patients
    void showAllPatients() {
        cout << "\n--- Patients in Queue ---\n";

        auto tempE = emergencyQueue;
        while (!tempE.empty()) {
            Patient p = tempE.top();
            tempE.pop();
            cout << "[EMERGENCY] ID: " << p.id << " Name: " << p.name 
                 << " Level: " << p.emergencyLevel << "\n";
        }

        auto tempN = normalQueue;
        while (!tempN.empty()) {
            Patient p = tempN.front(); tempN.pop();
            cout << "[NORMAL] ID: " << p.id << " Name: " << p.name << "\n";
        }

        if (emergencyQueue.empty() && normalQueue.empty())
            cout << "No patients currently waiting.\n";
    }
};

#endif
