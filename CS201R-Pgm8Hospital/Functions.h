#ifndef FUNCTIONS_H
#define FUNCTIONS_H


#include "Clinic.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <queue>  
#include <map> 
#include <string_view>

using namespace std;


// Define Clinic Constants
const string HEART_CLINIC = "Heart Clinic";
const string PULMONARY_CLINIC = "Pulmonary Clinic";
const string PLASTIC_SURGERY_CLINIC = "Plastic Surgery Clinic";


// Other Functions
queue<Patient> processPatients(const string& inputFile, ofstream& transFile);
bool isNumeric(const string& ssn);
void logTransaction(ofstream& transFile, const string& message);
string convertClinicName(const string& abbreviation);
void menu1(const string& clinicName, ofstream& transactionFile);
void displayClinicMenuOptions(ofstream& transFile);
void menu2(const string& clinicName, ofstream& transactionFile);


#endif
