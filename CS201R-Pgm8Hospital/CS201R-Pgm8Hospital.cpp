// CS201R-Pgm8Hospital.cpp : This file contains the 'main' function. Program execution begins and ends there.
//NAME: Hajar Wilkes
//DATE: Dec. 5, 2024
//CS201R PROF. GLADBACH

#include <iostream>
#include <fstream>
#include <sstream>
#include "Functions.h"
#include <iomanip> // Include for setw
#include <cctype>  // For checking numeric SSN



using namespace std;

int main() {
    const std::string filename = "patient.csv";

    // Parse patients from CSV
    vector<Patient> parsedPatients = parseCSV(filename);

    // Add parsed patients to the global patients vector
    patients.insert(patients.end(), parsedPatients.begin(), parsedPatients.end());

    // Display all patients (initial list from CSV)
    std::cout << std::left
        << std::setw(30) << "CLINIC"
        << std::setw(15) << "FIRST NAME"
        << std::setw(15) << "LAST NAME"
        << std::setw(10) << "SSN"
        << std::endl;

    std::cout << std::string(65, '-') << std::endl;

    for (const auto& patient : patients) {
        std::cout << std::left
            << std::setw(30) << patient.clinicName
            << std::setw(15) << patient.firstName
            << std::setw(15) << patient.lastName
            << std::setw(10) << patient.SSN
            << std::endl;
    }

    menu1(); // Start Menu 1
    return 0;
}