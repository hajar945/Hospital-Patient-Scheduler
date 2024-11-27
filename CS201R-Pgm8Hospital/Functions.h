#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <queue>  

using namespace std;

// Define Clinic Constants
const string HEART_CLINIC = "Heart Clinic";
const string PULMONARY_CLINIC = "Pulmonary Clinic";
const string PLASTIC_SURGERY_CLINIC = "Plastic Surgery Clinic";




// Struct to hold patient information
struct Patient {
    string clinicName;
    string firstName;
    string lastName;
    string SSN;
    bool isCritical = false;  // For critical patients
};


queue<Patient> processPatients(const string& inputFile, ofstream& transFile);
bool isNumeric(const string& ssn);
void logTransaction(ofstream& transactionFile, const string& message);
string convertClinicName(const string& abbreviation);
void menu1();
void displayClinicMenuOptions();

void addNewPatient(const string& clinicName, ofstream& transFile);
void addCriticalPatient(const string& clinicName, const string& transactionFile);


void displayQueue(const string& clinicName);
void menu2(const string& clinicName, ofstream& transactionFile);



