#include "Functions.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cctype>  // For checking numeric SSN
#include <queue>
#include <iomanip> // Include for setw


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

        // Ensure valid input
        if (std::cin.fail()) {
            std::cin.clear(); // Clear error state
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Discard invalid input
            std::cout << "Invalid input. Please enter a number between 1 and 6.\n";
            continue; // Restart the loop
        }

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
           // Validate SSN
            if (SSN.empty() || !std::all_of(SSN.begin(), SSN.end(), ::isdigit)) {
                std::cout << "Invalid SSN! Operation canceled." << std::endl;
                break;
            }

            // Assuming you have a vector to store patients
            patients.push_back(Patient{ clinicName, firstName, lastName, SSN });
            std::cout << "\nPatient " << firstName << " " << lastName << " added to " << clinicName << " waiting room!" << std::endl;
            break;
        }
        case 2: {
            // Critical patient addition
            string firstName, lastName, SSN;
            std::cout << "Enter First Name: ";
            std::cin >> firstName;
            std::cout << "Enter Last Name: ";
            std::cin >> lastName;
            std::cout << "Enter SSN: ";
            std::cin >> SSN;

            // Validate SSN
            if (SSN.empty() || !std::all_of(SSN.begin(), SSN.end(), ::isdigit)) {
                std::cout << "Invalid SSN! Operation canceled." << std::endl;
                break;
            }

            // Add critical patient at the beginning of the queue
            patients.insert(patients.begin(), Patient{ clinicName, firstName, lastName, SSN, true });  // true for critical patient
            std::cout << "\nCritical patient added!" << std::endl;
            break;
        }
        case 3:
            cout << "\nTaking out patient for operation in " << clinicName << endl;
            // Implement operation functionality here
            break;
        case 4:
            cout << "\nCancelling patient in " << clinicName << endl;
            // Implement cancel functionality here
            break;
        case 5: {
            std::cout << "\nListing patients in the " << clinicName << " waiting room." << std::endl;

            // Filter patients by the clinic name
            bool hasPatients = false;

            // Print the header
            std::cout << std::left
                << std::setw(30) << "CLINIC"
                << std::setw(15) << "FIRST NAME"
                << std::setw(15) << "LAST NAME"
                << std::setw(10) << "SSN"
                << std::setw(10) << "STATUS"
                << std::endl;

            std::cout << std::string(80, '-') << std::endl;

            // Iterate through the patients and display only those matching the current clinic
            for (const auto& patient : patients) {
                if (patient.clinicName == clinicName) {  // Check if the patient is in the current clinic
                    hasPatients = true;
                    std::cout << std::left
                        << std::setw(30) << patient.clinicName
                        << std::setw(15) << patient.firstName
                        << std::setw(15) << patient.lastName
                        << std::setw(10) << patient.SSN
                        << std::setw(10) << (patient.isCritical ? "Critical" : "Regular")
                        << std::endl;
                }
            }

            // If no patients were found for the clinic
            if (!hasPatients) {
                std::cout << "No patients in the queue for " << clinicName << "!" << std::endl;
            }

            break;
        }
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
    std::queue<Patient> criticalQueue;  // Queue for critical patients
    std::queue<Patient> regularQueue;   // Queue for regular patients
    const int maxPatients = 10;  // Max patients in total

public:
    // Function to add a new patient to the appropriate queue
    void addPatient(const Patient& patient) {
        if (criticalQueue.size() + regularQueue.size() < maxPatients) {
            if (patient.isCritical) {
                criticalQueue.push(patient);
                std::cout << "Critical patient added: " << patient.firstName << " " << patient.lastName << std::endl;
            }
            else {
                regularQueue.push(patient);
                std::cout << "Regular patient added: " << patient.firstName << " " << patient.lastName << std::endl;
            }
            // Write transaction to file
            writeTransactionToFile(patient);
        }
        else {
            std::cout << "Department is full! Cannot add more patients." << std::endl;
        }
    }

    // Function to display all patients in the queue
    void displayQueue() {
        std::cout << "\nCritical Patients: " << std::endl;
        while (!criticalQueue.empty()) {
            Patient patient = criticalQueue.front();
            std::cout << patient.firstName << " " << patient.lastName << " (SSN: " << patient.SSN << ")" << std::endl;
            criticalQueue.pop();
        }

        std::cout << "\nRegular Patients: " << std::endl;
        while (!regularQueue.empty()) {
            Patient patient = regularQueue.front();
            std::cout << patient.firstName << " " << patient.lastName << " (SSN: " << patient.SSN << ")" << std::endl;
            regularQueue.pop();
        }
    }

    // Function to write transaction to file
    void writeTransactionToFile(const Patient& patient) {
        std::ofstream transactionFile("transactions.txt", std::ios::app);
        if (transactionFile.is_open()) {
            transactionFile << "Patient added: " << patient.firstName << " " << patient.lastName
                << " (SSN: " << patient.SSN << ") - Critical: " << (patient.isCritical ? "Yes" : "No") << std::endl;
            transactionFile.close();
        }
        else {
            std::cout << "Error writing to transaction file." << std::endl;
        }
    }
};
