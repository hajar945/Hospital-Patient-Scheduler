#include "Functions.h"
#include "Clinic.h"


#include <sstream>
#include <fstream> 
#include <algorithm>
#include <iostream>
#include <string>
#include <queue>  
#include <iomanip>
#include <map> 
#include <string_view>

using namespace std;



// Sample global queue for storing patients
queue<Patient> patients;
queue<Patient> criticalPatients;  // Critical patients
queue<Patient> regularPatients;   // Regular patients

// Print patients for each clinic only once
map<string, vector<Patient>> clinicPatients;  // Map to group patients by clinic

// Function to convert clinic abbreviations to full names
string convertClinicName(const string& abbreviation) {
    if (abbreviation == "PC") return "Pulmonary Clinic";
    if (abbreviation == "HC") return "Heart Clinic";
    if (abbreviation == "PSC") return "Plastic Surgery Clinic";
    return "Invalid Clinic"; // Handle invalid clinic names
}

// Function to check if SSN is numeric
bool isNumeric(const string& ssn) {
    return !ssn.empty() && all_of(ssn.begin(), ssn.end(), ::isdigit);
}

// Function to log transactions
void logTransaction(ofstream& transFile, const string& message) {
    if (transFile.is_open()) {
        transFile << "Transaction: " << message << endl;
        transFile.flush();  // Ensure immediate writing

        if (message.find("ERROR") != string::npos) {
            return;
        }
    }
    else {
        cout << "Error: Transaction file not open for logging!" << endl;
    }
    /*
    // Group regular patients by clinic
    queue<Patient> tempRegular = regularPatients;
    while (!tempRegular.empty()) {
        Patient p = tempRegular.front(); //Get the first patient in the queue (front() gets the patient at the front) and store it in a variable p
        tempRegular.pop(); //Remove the first patient from the queue (pop() removes the patient from the front of the queue after we've processed them)
        clinicPatients[p.clinicName].push_back(p); //Add the patient to a map
    }

    // Group critical patients by clinic
    queue<Patient> tempCritical = criticalPatients;
    while (!tempCritical.empty()) { 
        Patient p = tempCritical.front();
        tempCritical.pop();
        clinicPatients[p.clinicName].push_back(p);
    }
    */

    // Now print the patients grouped by clinic
    for (auto& clinic : clinicPatients) { // Loop through each clinic in the clinicPatients map
       // string clinicName, firstName, lastName, SSN;

      //  string fullClinicName = convertClinicName(clinicName);

        string clinicName = clinic.first;

        transFile << "\n" << clinicName << " END OF DAY REPORT:\n";
        transFile << "Clinic Name: " << clinicName << endl;

        transFile << "Clinic Patient's size: " << clinic.second.size() << endl;
        transFile << "Number of Clinics: " << clinicPatients.size() << endl;

        for (auto& p : clinic.second) {
            if (p.isCritical) {
                transFile << p.clinicName << " Patient (Critical): " << p.firstName << " " << p.lastName
                    << " was added to the waiting room.\n";

            }
            else {
                transFile << p.clinicName << " Patient (Regular): " << p.firstName << " " << p.lastName
                    << " was added to the waiting room.\n";
            }
        }
    }
}

// Function to process patients from CSV file and update the queue
queue<Patient> processPatients(const string& inputFile, ofstream& transFile) {
    ifstream file(inputFile);
    string line;

    int heartCount = 0, pulmonaryCount = 0, plasticSurgeryCount = 0;
    const int maxCapacity = 10;

    while (getline(file, line)) {
        stringstream ss(line);
        string clinicName, firstName, lastName, SSN;

        // Parse the line into fields
        getline(ss, clinicName, ',');
        getline(ss, firstName, ',');
        getline(ss, lastName, ',');
        getline(ss, SSN, ',');

        string fullClinicName = convertClinicName(clinicName);

        if (fullClinicName == "Invalid Clinic") {

            logTransaction(transFile, "ERROR: Invalid clinic name in line: " + line);
            continue;
        }

        if (!isNumeric(SSN)) {
            logTransaction(transFile, "ERROR: Invalid SSN in line: " + line);
            continue;
        }

        // Check clinic capacity
        if ((fullClinicName == "Heart Clinic" && heartCount >= maxCapacity) ||
            (fullClinicName == "Pulmonary Clinic" && pulmonaryCount >= maxCapacity) ||
            (fullClinicName == "Plastic Surgery Clinic" && plasticSurgeryCount >= maxCapacity)) {
            logTransaction(transFile, "ERROR: Clinic full for line: " + line);
            continue;
        }

        Patient patient = { fullClinicName, firstName, lastName, SSN };
        patients.push(patient);

        // Add to the appropriate queue
        regularPatients.push(patient);
        clinicPatients[clinicName].push_back(patient);

        if (fullClinicName == "Heart Clinic") heartCount++;
        else if (fullClinicName == "Pulmonary Clinic") pulmonaryCount++;
        else if (fullClinicName == "Plastic Surgery Clinic") plasticSurgeryCount++;

    }
    logTransaction(transFile, ""); //outside while loop to avoid repition of reading CSV


    file.close();
    return patients; // Return successfully processed patients
}


// Function to add a new patient to the queue
void Clinic::addNewPatient(const string& clinicName, ofstream& transFile) {

    // Check if clinic capacity is already full
    int heartCount = 0, pulmonaryCount = 0, plasticSurgeryCount = 0;
    const int maxCapacity = 10;

    // Count the number of patients in each clinic
    queue<Patient> tempQueue = patients;
    while (!tempQueue.empty()) {
        Patient p = tempQueue.front();
        tempQueue.pop();
        if (p.clinicName == "Heart Clinic") heartCount++;
        else if (p.clinicName == "Pulmonary Clinic") pulmonaryCount++;
        else if (p.clinicName == "Plastic Surgery Clinic") plasticSurgeryCount++;
    }

    if ((clinicName == "Heart Clinic" && heartCount >= maxCapacity) ||
        (clinicName == "Pulmonary Clinic" && pulmonaryCount >= maxCapacity) ||
        (clinicName == "Plastic Surgery Clinic" && plasticSurgeryCount >= maxCapacity)) {
        cout << "ERROR: " << clinicName << " is full. Cannot add more patients." << endl;
        return;
    }



    string firstName, lastName, SSN;
    cout << "Enter First Name: ";
    cin >> firstName;
    cout << "Enter Last Name: ";
    cin >> lastName;
    cout << "Enter SSN: ";
    cin >> SSN;

    // Validate SSN
    if (!isNumeric(SSN)) {
        cout << "ERROR: Invalid SSN. SSN must be numeric. Operation canceled." << endl;
        transFile << "ERROR: Invalid SSN. SSN must be numeric. Operation canceled." << endl;

        return;
    }

    // Add patient to the queue
    Patient newPatient = { clinicName, firstName, lastName, SSN };
    patients.push(newPatient);
    regularPatients.push(newPatient);
    clinicPatients[clinicName].push_back(newPatient);


    // Check if file is open for appending
    if (!transFile.is_open()) {
        cout << "Error opening transaction file for appending!" << endl;
        return;
    }
    /*else {

        // Group regular patients by clinic
        queue<Patient> tempRegular = regularPatients;
        while (!tempRegular.empty()) {
            Patient p = tempRegular.front();
            tempRegular.pop();
        }
        // Now print the patients grouped by clinic
        for (auto& clinic : clinicPatients) {
            string clinicName = clinic.first;
            transFile << "\n" << clinicName << " END OF DAY REPORT:\n";

            for (auto& p : clinic.second) {
                if (p.isCritical) {
                    transFile << clinicName << " Patient (Critical): " << p.firstName << " " << p.lastName
                        << " was added to the waiting room.\n";
                }
                else {
                    transFile << clinicName << " Patient (Regular): " << p.firstName << " " << p.lastName
                        << " was added to the waiting room.\n";
                }
            }
        }

    }*/

  
    // Log the transaction
    transFile << "SUCCESS: Added new patient - " << firstName << " " << lastName << " SSN: " << SSN << endl;


    // Confirm patient information
    cout << "\nPatient Added: " << firstName << " " << lastName << " [" << SSN << "] to " << clinicName << endl;
    cout << "\nPress any key to return to the clinic menu...";
    cin.ignore();
    cin.get();
}



// Function to add a critical patient to the critical queue
void Clinic::addCriticalPatient(const string& clinicName, ofstream& transFile) {
    // ofstream transFile(transactionFile, ios::trunc);

     // Count the number of patients in the specified clinic
    int heartCount = 0, pulmonaryCount = 0, plasticSurgeryCount = 0;
    const int maxCapacity = 10;

    // Count patients in the queue
    queue<Patient> tempQueue = patients;
    while (!tempQueue.empty()) {
        Patient p = tempQueue.front();
        tempQueue.pop();
        if (p.clinicName == "Heart Clinic") heartCount++;
        else if (p.clinicName == "Pulmonary Clinic") pulmonaryCount++;
        else if (p.clinicName == "Plastic Surgery Clinic") plasticSurgeryCount++;
    }

    // Check if clinic capacity is exceeded
    if ((clinicName == "Heart Clinic" && heartCount >= maxCapacity) ||
        (clinicName == "Pulmonary Clinic" && pulmonaryCount >= maxCapacity) ||
        (clinicName == "Plastic Surgery Clinic" && plasticSurgeryCount >= maxCapacity)) {
        cout << "ERROR: " << clinicName << " is full. Cannot add more patients." << endl;
        transFile << "ERROR: " << clinicName << " is full. Cannot add more patients." << endl;

        return;
    }

    // Collect patient data
    string firstName, lastName, SSN;
    cout << "Enter First Name: ";
    cin >> firstName;
    cout << "Enter Last Name: ";
    cin >> lastName;
    cout << "Enter SSN: ";
    cin >> SSN;

    if (!isNumeric(SSN)) {
        cout << "ERROR: Invalid SSN. SSN must be numeric. Operation canceled." << endl;
        transFile << "ERROR: Invalid SSN. SSN must be numeric. Operation canceled." << endl;


        return;
    }

    // Add patient to the critical queue
    Patient criticalPatient = { clinicName, firstName, lastName, SSN };
    criticalPatients.push(criticalPatient);
    patients.push(criticalPatient);
    clinicPatients[clinicName].push_back(criticalPatient);

    transFile << "SUCCESS: Added Critical patient - " << firstName << " " << lastName << " SSN: " << SSN << endl;

    cout << "\nCritical Patient Added: " << firstName << " " << lastName
        << " [" << SSN << "] to " << clinicName << endl;
    cout << "\nPress any key to return to the clinic menu...";
    cin.ignore();
    cin.get();
}


void Clinic::operatePatient(const string& clinicName, ofstream& transFile) {
    bool patientFound = false;
    // Process critical patients first
    queue<Patient> tempCritical;
    while (!criticalPatients.empty()) {
        Patient p = criticalPatients.front();
        criticalPatients.pop();
        if (!patientFound && p.clinicName == clinicName) {
            patientFound = true;
            cout << p.clinicName << " Critical Patient: " << p.firstName << " " << p.lastName
                << " was taken to the operating room.\n";
            if (transFile.is_open()) {
                transFile << "Critical Patient " << p.firstName << " " << p.lastName << " was taken to the " << p.clinicName
                    << " operating room\n";
            }
        }
        else {
            tempCritical.push(p);  // Keep other patients
        }
    }
    criticalPatients = tempCritical;
    if (patientFound) return;
    // Process regular patients if no critical patient was found
    queue<Patient> tempRegular;
    while (!regularPatients.empty()) {
        Patient p = regularPatients.front();
        regularPatients.pop();
        if (!patientFound && p.clinicName == clinicName) {
            patientFound = true;
            cout << p.clinicName << " Regular Patient: " << p.firstName << " " << p.lastName
                << " was taken to the operating room.\n";
            if (transFile.is_open()) {
                transFile << "Regular Patient " << p.firstName << " " << p.lastName << " was taken to the " << p.clinicName
                    << " operating room\n";
            }
        }
        else {
            tempRegular.push(p);  // Keep other patients
        }
    }
    regularPatients = tempRegular;
    // Remove the operated patient from the global queue
    if (patientFound) {
        queue<Patient> tempPatients;
        while (!patients.empty()) {
            Patient p = patients.front();
            patients.pop();
            if (p.clinicName == clinicName && patientFound) {
                patientFound = false;  // Operated patient removed
            }
            else {
                tempPatients.push(p);
            }
        }
        patients = tempPatients;

    }
    else {
        cout << "No patients found in " << clinicName << " for operation.\n";
        transFile << "No patients found in " << clinicName << " for operation.\n";

    }
}

// Function to cancel a patient
void Clinic::cancelPatient(ofstream& transFile, const string& clinicName, const map<string, Clinic*>& allClinics) {
    string SSN;
    cout << "Enter SSN of the patient to cancel: ";
    cin >> SSN;

    bool patientFound = false;
    string patientName;

    // Search for the patient in regular patients
    queue<Patient> tempRegular;
    while (!regularPatients.empty()) {
        Patient p = regularPatients.front();
        regularPatients.pop();
        if (p.SSN == SSN) {
            if (p.clinicName == clinicName) { // Check if the SSN matches the selected clinic
                patientName = p.firstName + " " + p.lastName;
                patientFound = true;
                // Log cancellation
                if (transFile.is_open()) {
                    transFile << "CANCEL: Patient " << patientName << " [" << SSN << "] cancelled from the queue of " << clinicName << ".\n";
                }
                cout << endl << clinicName << " Patient " << patientName << " [" << SSN << "] was removed from the waiting list.\n";
                continue; // Skip adding this patient back to the queue
            }
            tempRegular.push(p); // Add back to the queue
            continue;
        
        }
        tempRegular.push(p);
    }
    regularPatients = tempRegular;

    // Search for the patient in critical patients
    queue<Patient> tempCritical;
    while (!criticalPatients.empty()) {
        Patient p = criticalPatients.front();
        criticalPatients.pop();
        if (p.SSN == SSN) {
            if (p.clinicName == clinicName) { // Check if the SSN matches the selected clinic
                patientName = p.firstName + " " + p.lastName;
                patientFound = true;
                // Log cancellation
                if (transFile.is_open()) {
                    transFile << "CANCEL: Patient " << patientName << " [" << SSN << "] cancelled from the queue of " << clinicName << ".\n";
                }
                cout << endl << clinicName << " Patient " << patientName << " [" << SSN << "] was removed from the waiting list.\n";
                continue; // Skip adding this patient back to the queue
            }
            else {
                //cout << "Selected patient is found in " << p.clinicName << ", not " << clinicName << ".\n";
                if (transFile.is_open()) {
                    transFile << "ERROR: Patient with SSN " << SSN << " found in " << p.clinicName << ", not " << clinicName << ".\n";
                    cout << "ERROR: Patient with SSN " << SSN << " found in " << p.clinicName << ", not " << clinicName << ".\n";

                }
                tempCritical.push(p); // Add back to the queue
                continue;
            }
        }
        tempCritical.push(p);
    }
    criticalPatients = tempCritical;

    // If patient not found in either queue, print the message
    if (!patientFound) {
        cout << "Patient with SSN " << SSN << " does not exist in " << clinicName << ".\n";
    }
}

// Function to display the queue for a specific clinic
void Clinic::displayQueue(const string& clinicName, ofstream& transFile) const {
    cout << "\nListing all patients in the " << clinicName << " queue.\n";
    cout << left << setw(25) << "CLINIC"
        << setw(25) << "NAME"
        << setw(15) << "SSN"
        << setw(10) << "STATUS" << endl;
    cout << string(70, '-') << endl;


    transFile << "\nListing all patients in the " << clinicName << " queue.\n";
    transFile << left << setw(25) << "CLINIC"
        << setw(25) << "NAME"
        << setw(15) << "SSN"
        << setw(10) << "STATUS" << endl;
    transFile << string(70, '-') << endl;

    bool found = false;

    // List critical patients first
    queue<Patient> tempCritical = criticalPatients; // Temporary queue
    while (!tempCritical.empty()) {
        Patient p = tempCritical.front();
        tempCritical.pop();

        if (p.clinicName == clinicName) {
            found = true;
            cout << left << setw(25) << p.clinicName
                << setw(25) << (p.firstName + " " + p.lastName)
                << setw(15) << p.SSN
                << setw(10) << "Critical" << endl;

            transFile << left << setw(25) << p.clinicName
                << setw(25) << (p.firstName + " " + p.lastName)
                << setw(15) << p.SSN
                << setw(10) << "Critical" << endl;
        }
    }

    // List regular patients
    queue<Patient> tempRegular = regularPatients; // Temporary queue
    while (!tempRegular.empty()) {
        Patient p = tempRegular.front();
        tempRegular.pop();

        if (p.clinicName == clinicName) {
            found = true;
            cout << left << setw(25) << p.clinicName
                << setw(25) << (p.firstName + " " + p.lastName)
                << setw(15) << p.SSN
                << setw(10) << "Regular" << endl;


            transFile << left << setw(25) << p.clinicName
                << setw(25) << (p.firstName + " " + p.lastName)
                << setw(15) << p.SSN
                << setw(10) << "Regular" << endl;
        }
    }

    if (!found) {
        cout << "\nNo patients found for the specified clinic.\n";
    }

    cout << "\nPress any key to return to the clinic menu...";
    cin.ignore();
    cin.get();
}

void displayClinicMenu() {
    std::cout << "\nKC RESEARCH HOSPITAL" << std::endl;
    std::cout << "1: Heart Clinic" << std::endl;
    std::cout << "2: Pulmonary Clinic" << std::endl;
    std::cout << "3: Plastic Surgery" << std::endl;
    std::cout << "4: Quit" << std::endl;
    std::cout << "Please enter the clinic of interest: ";
}

void menu1(const string& clinicName, ofstream& transactionFile) {
    int choice;
    while (true) {

        //void displayQueue(const string & clinicName, ofstream & transFile);

        displayClinicMenu();
        cin >> choice;
        Clinic clinic; // Create an instance of Clinic class


        // Check if the input is valid
        if (cin.fail()) {
            cin.clear();  // Clear error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Ignore invalid input
            cout << "Invalid input. Please enter a number between 1 and 4.\n";
            continue;  // Prompt the user again for valid input
        }

        switch (choice) {
        case 1:
            transactionFile << "\n================== HEART CLINIC WAS SELECTED =====================\n";
            menu2("Heart Clinic", transactionFile);

            break;
        case 2:
            transactionFile << "\n================== PULMONARY CLINIC WAS SELECTED =====================\n";

            menu2("Pulmonary Clinic", transactionFile);

            break;
        case 3:
            transactionFile << "\n================== PLASTIC SURGERY CLINIC WAS SELECTED =====================\n";

            menu2("Plastic Surgery Clinic", transactionFile);

            break;
        case 4:
            transactionFile << "\n================== PROGRAM EXITED =====================\n";

            cout << "\nExiting the program..." << endl;
            logTransaction(transactionFile, ""); //outside while loop to avoid repition of reading CSV
            
            clinic.displayQueue(clinicName, transactionFile);  // Use the improved displayQueue function


            transactionFile.flush();  // Ensure all data is written
            transactionFile.close(); // Close file when done

            return;  // Exit the loop and terminate the program
        default:
            cout << "Invalid input. Please enter a number between 1 and 4." << endl;
            break;  // Re-prompt the user for valid input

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

void menu2(const string& clinicName, ofstream& transactionFile) {
    int choice;



    while (true) {
        cout << "\nWelcome to the " << clinicName << endl;
        displayClinicMenuOptions();  // Display the same options for all clinics


        cin >> choice;

        // Ensure valid input
        if (cin.fail()) {
            cin.clear();  // Clear error state
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Discard invalid input
            cout << "Invalid input. Please enter a number between 1 and 6.\n";
            continue;  // Restart the loop
        }


        Clinic clinic; // Create an instance of Clinic class

        switch (choice) {
        case 1: {

            // Add a regular patient
            clinic.addNewPatient(clinicName, transactionFile);
            break;
        }
        case 2: {
            clinic.addCriticalPatient(clinicName, transactionFile);
            break;

        }

        case 3: {
            clinic.operatePatient(clinicName, transactionFile);
            break;
        }
        case 4: {

            std::map<std::string, Clinic*> allClinics;

            clinic.cancelPatient(transactionFile, clinicName, allClinics);

            break;
        }
        case 5: {
            // List patients
            clinic.displayQueue(clinicName, transactionFile);  // Use the improved displayQueue function
            break;
        }

        case 6: {
            cout << "\nReturning to main clinic menu...\n";

            return;  // Return to Menu 1
        }
        default:
            cout << "Invalid input. Please enter a number between 1 and 6.\n";

        }
    }
}
