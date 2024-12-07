#ifndef CLINIC_H
#define CLINIC_H

#include <queue>
#include <string>
#include <sstream>
#include <algorithm>
#include <iostream>
#include <limits>
#include <map> 
#include <string_view>


using namespace std;

// Struct to hold patient information
struct Patient {
    string clinicName;
    string firstName;
    string lastName;
    string SSN;
    bool isCritical = false;  // For critical patients
};


// Clinic class to manage patients
class Clinic {
private:

    string clinicName;
    queue<Patient> patientQueue;


public:
    // Default constructor
    Clinic();

    // Parameterized constructor
    Clinic(const string& name);


    // Keep track of patients added for end-of-day report
   // vector<Patient> patientsAdded;

    void logEndOfDayReport(ofstream& transFile);
    void logRemainingPatients(ofstream& transFile);
    void saveRescheduledPatientsToCSV(const string& filename);

    void addNewPatient(const string& clinicName, ofstream& transFile);    
    void addCriticalPatient(const string& clinicName, ofstream& transFile);
    void displayQueue(const string& clinicName, ofstream& transFile) const;
    void operatePatient(const string& clinicName, ofstream& transFile);
    void cancelPatient(ofstream& transFile, const string& clinicName, const map<string, Clinic*>& allClinics);
  //  void cancelPatient(ofstream& transFile);
};

#endif
