#include "Functions.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cctype>  // For checking numeric SSN
#include <queue>


using namespace std;


std::vector<Patient> patients; // Declare the patients vector globally here



vector<Patient> parseCSV(const std::string& filename) {
    vector<Patient> patients;
    ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Error: Unable to open file " << filename << std::endl;
        return patients;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string clinicAbbreviation, firstName, lastName, SSN;

        // Split the line by commas
        std::getline(ss, clinicAbbreviation, ',');
        std::getline(ss, firstName, ',');
        std::getline(ss, lastName, ',');
        std::getline(ss, SSN, ',');

        // Convert abbreviation to full clinic name
        std::string clinicName = getFullClinicName(clinicAbbreviation);

        // Add to the list of patients
        patients.push_back(Patient{ clinicName, firstName, lastName, SSN });
    }

    file.close();
    return patients;
}


// Helper function to convert clinic abbreviation to full name
std::string getFullClinicName(const std::string& abbreviation) {
    if (abbreviation == "HC") return "Heart Clinic";
    if (abbreviation == "PC") return "Pulmonary Clinic";
    if (abbreviation == "PSC") return "Plastic Surgery Clinic";
    return "Unknown Clinic"; // For invalid entries
}




void displayClinicMenu() {
    std::cout << "\nKC RESEARCH HOSPITAL" << std::endl;
    std::cout << "1: Heart Clinic" << std::endl;
    std::cout << "2: Pulmonary Clinic" << std::endl;
    std::cout << "3: Plastic Surgery" << std::endl;
    std::cout << "4: Quit" << std::endl;
    std::cout << "Please enter the clinic of interest: ";
}

void menu1() {
    int choice;
    while (true) {
        displayClinicMenu();
        std::cin >> choice;

        switch (choice) {
        case 1:
            menu2("Heart Clinic");
            break;
        case 2:
            menu2("Pulmonary Clinic");
            break;
        case 3:
            menu2("Plastic Surgery Clinic");
            break;
        case 4:
            std::cout << "\nExiting the program..." << std::endl;
            return;  // Exit the loop and terminate the program
        default:
            std::cout << "Invalid choice. Please enter a valid option (1-4)." << std::endl;
        }
    }
}


void displayClinicMenuOptions() {
    std::cout << "1: -Add Patient" << std::endl;
    std::cout << "2: -Add Critical Patient" << std::endl;
    std::cout << "3: -Take out patient for Operation" << std::endl;
    std::cout << "4: -Cancel Patient" << std::endl;
    std::cout << "5: -List Patients in Queue" << std::endl;
    std::cout << "6: -Change department or exit" << std::endl;
    std::cout << "Enter your choice:  ";
}

void menu2(const std::string& clinicName) {
    int choice;
    while (true) {
        std::cout << "\nWelcome to the " << clinicName << std::endl;
        displayClinicMenuOptions();  // Display the same options for all clinics

        std::cin >> choice;

        switch (choice) {
        case 1: {
            string firstName, lastName, SSN;
            cout << "Enter First Name: ";
            cin >> firstName;
            cout << "Enter Last Name: ";
            std::cin >> lastName;
            std::cout << "Enter SSN: ";
            std::cin >> SSN;

            // Check if SSN is valid
            if (SSN.empty() || !isdigit ) {
                cout << "Invalid SSN! Operation canceled." << endl;
               // return 0;  // Exit the function if SSN is invalid
            }

            // Assuming you have a vector to store patients
            patients.push_back(Patient{ clinicName, firstName, lastName, SSN });
            std::cout << "\nPatient added!" << std::endl;
            break;
        }
        case 2:
            cout << "\nAdding critical patient to " << clinicName << endl;
            // Implement the function for critical patient here
            break;
        case 3:
            cout << "\nTaking out patient for operation in " << clinicName << endl;
            // Implement operation functionality here
            break;
        case 4:
            cout << "\nCancelling patient in " << clinicName << endl;
            // Implement cancel functionality here
            break;
        case 5:
            cout << "\nListing patients in queue for " << clinicName <<endl;
            // Implement patient listing here
            break;
        case 6:
            cout << "\nReturning to main clinic menu...\n";
            return;  // Return to Menu 1
        default:
            cout << "Invalid choice. Please enter a valid option (1-6).\n";
        }
    }
}

class DepartmentQueue {
private:
    std::queue<Patient> patientQueue;
    const int maxPatients = 10;  // Max number of patients per department

public:
    void addPatient(const Patient& patient) {
        if (patientQueue.size() < maxPatients) {
            patientQueue.push(patient);
            logTransaction(patient);
            cout << "Patient added to the " << patient.clinicName << " queue:" << endl;
            cout << "Name: " << patient.firstName << " " << patient.lastName << endl;
            cout << "SSN: " << patient.SSN << endl;
        }
        else {
            cout << "Cannot add patient. Department is full!" << endl;
        }
    }

    void logTransaction(const Patient& patient) {
        ofstream outFile("transaction_log.txt", ios::app);
        if (outFile.is_open()) {
            outFile << patient.clinicName << " Patient (Regular): " << patient.firstName << " " << patient.lastName << " was added to the waiting room." << endl;
        }
    }

    void displayQueue() {
        if (!patientQueue.empty()) {
            queue<Patient> tempQueue = patientQueue;  // Copy to avoid modifying the original
            while (!tempQueue.empty()) {
                Patient patient = tempQueue.front();
                cout << patient.firstName << " " << patient.lastName << " (SSN: " << patient.SSN << ")" << endl;
                tempQueue.pop();
            }
        }
        else {
            cout << "No patients in the queue!" << endl;
        }
    }
};
