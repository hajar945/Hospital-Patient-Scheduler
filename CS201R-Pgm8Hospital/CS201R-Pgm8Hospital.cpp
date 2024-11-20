// CS201R-Pgm8Hospital.cpp : This file contains the 'main' function. Program execution begins and ends there.
//NAME: Hajar Wilkes
//DATE: Dec. 5, 2024
//CS201R PROF. GLADBACH


#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>
#include "Functions.h"

using namespace std;

int main() {
    ifstream inputFile("patient.csv");
    ofstream transactionFile("transaction.txt");

    if (!inputFile.is_open()) {
        cerr << "Error opening input file!" << endl;
        return 1;
    }

    if (!transactionFile.is_open()) {
        cerr << "Error opening transaction file!" << endl;
        return 1;
    }

    string line;
    vector<Clinic> clinics;

    // Skip the header (if any)
    getline(inputFile, line);

    while (getline(inputFile, line)) {
        stringstream ss(line);
        string clinicName, firstName, lastName, ssn;

        // Read the CSV line into variables
        getline(ss, clinicName, ',');
        getline(ss, firstName, ',');
        getline(ss, lastName, ',');
        getline(ss, ssn, ',');

        // Process each patient
        processPatient(clinicName, firstName, lastName, ssn, clinics, transactionFile);
    }

    inputFile.close();
    transactionFile.close();

    return 0;
}
