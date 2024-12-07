// CS201R-Pgm8Hospital.cpp : This file contains the 'main' function. Program execution begins and ends there.
//NAME: Hajar Wilkes
//DATE: Dec. 4, 2024
//CS201R PROF. GLADBACH
// Aid from ChatGPT with numerous tweaks and adjustments
 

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
   
    menu1("", transactionFile);
    transactionFile.close();
    return 0;
}