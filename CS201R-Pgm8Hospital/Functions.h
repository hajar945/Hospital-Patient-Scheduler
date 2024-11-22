#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <vector>
#include <string>
#include <queue>

using namespace std;

struct Patient {
    std::string clinicName;
    std::string firstName;
    std::string lastName;
    std::string SSN;
  //indicate if the patient is critical
    bool isCritical = false; // Default to non-critical

};


// Declare global patients vector
extern vector<Patient> patients;

// Declare functions here
string getFullClinicName(const std::string& abbreviation);
void menu1();
void menu2(const std::string& clinicName);
vector<Patient> parseCSV(const std::string& filename);  // Add this declaration

#endif // FUNCTIONS_H
