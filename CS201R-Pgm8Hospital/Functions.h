#pragma once

#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <string>
#include <vector>
#include <fstream>

// Data structure to store clinic patients
struct Clinic {
    std::string name;
    std::vector<std::string> patients;  // Will store SSNs of the patients
};



const int MAX_PATIENTS_PER_CLINIC = 10;

bool isValidClinic(const std::string& clinicName);
bool isValidSSN(const std::string& ssn);
void processPatient(const std::string& clinicName, const std::string& firstName, const std::string& lastName, const std::string& ssn, std::vector<Clinic>& clinics, std::ofstream& transactionFile);

#endif


