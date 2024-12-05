// CS201R-Pgm8Hospital.cpp : This file contains the 'main' function. Program execution begins and ends there.
//NAME: Hajar Wilkes
//DATE: Dec. 4, 2024
//CS201R PROF. GLADBACH

 

#include "Functions.h"
#include "Clinic.h"

#include <sstream>
#include <algorithm>
#include <iostream>
#include <limits>
#include <map> 
#include <string_view>


using namespace std;

int main() {
    

    ofstream transactionFile;
    transactionFile.open("transaction.txt", ios_base::out); // Reset the file on each run
  

    // Get successfully processed patients
    queue<Patient> patients = processPatients("patient.csv", transactionFile);

    // Print patient details
    queue<Patient> tempQueue = patients;  // Make a copy of the queue for iteration
    while (!tempQueue.empty()) {
        const Patient& p = tempQueue.front();  // Access the patient at the front
        cout << "Clinic: " << p.clinicName
            << ", Name: " << p.firstName << " " << p.lastName
            << ", SSN: " << p.SSN << endl;
        tempQueue.pop();  // Pop from the temporary queue, not the original
    }

    cout << "Processing complete. Check transactions.txt for results." << endl;

    menu1("", transactionFile);
    transactionFile.close();
    return 0;
}