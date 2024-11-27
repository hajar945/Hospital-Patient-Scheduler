// CS201R-Pgm8Hospital.cpp : This file contains the 'main' function. Program execution begins and ends there.
//NAME: Hajar Wilkes
//DATE: Dec. 4, 2024
//CS201R PROF. GLADBACH


/*  
           ----      LEFT OFF     ----- 

* Added the 'Add new Patient' function and it works 

* The transaction file writing is strange . . must fix it 
     so that i dont have to manually close it and open it myself 

* Got started on 'Add Critical Patient' and 'Display Queue' function 
    . . doesn't work though 




*/
#include "Functions.h"
#include <sstream>
#include <algorithm>
#include <iostream>
#include <limits>


using namespace std;

int main() {

    ofstream transactionFile("transaction.txt");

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
    
    menu1();
    transactionFile.flush();  // Ensure all data is written
    transactionFile.close(); // Close file when done
    return 0;
}