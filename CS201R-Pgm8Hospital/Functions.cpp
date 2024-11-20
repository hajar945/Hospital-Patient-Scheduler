#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>
#include "Functions.h"
using namespace std;


// Function to check if the clinic name is valid
bool isValidClinic(const string& clinicName) {
    return (clinicName == "HC" || clinicName == "PC" || clinicName == "PSC");
}

// Function to check if SSN is valid (only numeric characters)
bool isValidSSN(const string& ssn) {
    if (ssn.empty()) return false;
    for (char ch : ssn) {
        if (!isdigit(ch)) return false;  // SSN must be numeric
    }
    return true;
}

// Function to process each patient and add them to the clinic
void processPatient(const string& clinicName, const string& firstName, const string& lastName, const string& ssn, vector<Clinic>& clinics, ofstream& transactionFile) {
    // Check if the clinic name is valid
    if (!isValidClinic(clinicName)) {
        transactionFile << "Invalid clinic: " << clinicName << ", Patient: " << firstName << " " << lastName << ", SSN: " << ssn << endl;
        return;
    }

    // Find the clinic
    Clinic* clinic = nullptr;
    for (auto& c : clinics) {
        if (c.name == clinicName) {
            clinic = &c;
            break;
        }
    }

    // If clinic is full, reject patient
    if (clinic && clinic->patients.size() >= MAX_PATIENTS_PER_CLINIC) {
        transactionFile << "Clinic full, cannot add patient: " << firstName << " " << lastName << ", SSN: " << ssn << " to clinic " << clinicName << endl;
        return;
    }

    // If clinic doesn't exist, create a new one
    if (!clinic) {
        clinics.push_back({ clinicName });
        clinic = &clinics.back();
    }

    // Check if SSN is valid
    if (!isValidSSN(ssn)) {
        transactionFile << "Invalid SSN: " << ssn << ", Patient: " << firstName << " " << lastName << endl;
        return;
    }

    // Add patient to the clinic
    clinic->patients.push_back(ssn);
    transactionFile << "Patient added: " << firstName << " " << lastName << ", SSN: " << ssn << " to clinic " << clinicName << endl;
}
