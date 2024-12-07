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

vector<string> actionLog; // Stores all actions for end-of-day reporting
map<string, vector<Patient>> remainingPatients; // Tracks patients left in queues by clinic.

map<string, vector<string>> actionLogGrouped; // Action log grouped by clinic name

vector<Patient> patientsAdded;

// Sample global queue for storing patients
queue<Patient> patients;
queue<Patient> criticalPatients;  // Critical patients
queue<Patient> regularPatients;   // Regular patients


// Function to convert clinic abbreviations to full names
string convertClinicName(const string& clinicIdentifier) {
    // Handle abbreviations
    if (clinicIdentifier == "HC" || clinicIdentifier == "Heart Clinic") return "Heart Clinic";
    if (clinicIdentifier == "PC" || clinicIdentifier == "Pulmonary Clinic") return "Pulmonary Clinic";
    if (clinicIdentifier == "PSC" || clinicIdentifier == "Plastic Surgery Clinic") return "Plastic Surgery Clinic";
    return "Invalid Clinic"; // Handle invalid clinic names
}


// Function to check if SSN is numeric
bool isNumeric(const string& ssn) {
    return !ssn.empty() && all_of(ssn.begin(), ssn.end(), ::isdigit);
}

// Function to log transactions
void logTransaction(ofstream& transFile, const string& message) {
    if (transFile.is_open()) {
        transFile << message << endl;
        transFile.flush();  // Ensure immediate writing

        if (message.find("ERROR") != string::npos) {
            return;
        }
    }
    else {
        cout << "Error: Transaction file not open for logging!" << endl;
    }

}
void Clinic::logEndOfDayReport(ofstream& transFile) {
    transFile << "END OF DAY REPORT BY CLINIC:\n\n";

    // Ensure all remaining patients are logged
    logRemainingPatients(transFile);
    if (actionLogGrouped.empty()) {
        transFile << "No transactions occurred today.\n";
        return;
    }

    for (const auto& clinicEntry : actionLogGrouped) {
        const string& clinicName = clinicEntry.first;
        const vector<string>& logMessages = clinicEntry.second;
        transFile << clinicName << " End of Day Report:\n";
        for (const string& logMessage : logMessages) {
            transFile << "  " << logMessage << endl;
        }
       // logRemainingPatients(transFile);
        transFile << endl;
    }

    // Save remaining patients to CSV
    saveRescheduledPatientsToCSV("rescheduled_patients.csv");

    transFile.flush();
}

void Clinic::logRemainingPatients(ofstream& transFile) {
    while (!criticalPatients.empty()) {
        Patient patient = criticalPatients.front();
        criticalPatients.pop();

        string fullClinicName = convertClinicName(patient.clinicName);

        string message = fullClinicName + " Patient: " + patient.firstName + " " + patient.lastName + " was added to the schedule for tomorrow.\n";
        actionLogGrouped[fullClinicName].push_back(message);
        remainingPatients[fullClinicName].push_back(patient);
    }

    while (!regularPatients.empty()) {
        Patient patient = regularPatients.front();
        regularPatients.pop();

        string fullClinicName = convertClinicName(patient.clinicName);

        string message = fullClinicName + " Patient: " + patient.firstName + " " + patient.lastName + " was added to the schedule for tomorrow.\n";
        actionLogGrouped[fullClinicName].push_back(message);
        remainingPatients[fullClinicName].push_back(patient);
    }
}

void Clinic::saveRescheduledPatientsToCSV(const string& filename) {
    ofstream rescheduleFile(filename);

    if (!rescheduleFile.is_open()) {
        cout << "Error: Could not open file for writing: " << filename << endl;
        return;
    }

    // Use remainingPatients for CSV writing
    for (const auto& entry : remainingPatients) {
        const string& clinicName = entry.first;
        const vector<Patient>& patients = entry.second;

        for (const Patient& patient : patients) {
            rescheduleFile << clinicName << ", " << patient.firstName << ", "
                << patient.lastName << "," << patient.SSN << endl;
        }
    }

    rescheduleFile.close();
    cout << "Remaining patients saved to " << filename << " for rescheduling.\n";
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

            string message = "ERROR - Invalid clinic name in line " + line + "\n";
            actionLogGrouped[fullClinicName].push_back(message); // Log by clinic name
            continue;
        }

        if (!isNumeric(SSN)) {
            string message = "ERROR - Invalid SSN in line " + line + "\n";
            actionLogGrouped[fullClinicName].push_back(message); // Log by clinic name
 
            continue;
        }

        // Check clinic capacity
        if ((fullClinicName == "Heart Clinic" && heartCount >= maxCapacity) ||
            (fullClinicName == "Pulmonary Clinic" && pulmonaryCount >= maxCapacity) ||
            (fullClinicName == "Plastic Surgery Clinic" && plasticSurgeryCount >= maxCapacity)) {
            string message = "ERROR - " + fullClinicName + " is full. " + firstName + " " + lastName + " can not be added.\n";
            actionLogGrouped[fullClinicName].push_back(message); // Log by clinic name
            continue;
        }

        Patient patient = { fullClinicName, firstName, lastName, SSN };
        patients.push(patient);
        patientsAdded.push_back(patient);  // Add to the list of patients added

        // Add to the appropriate queue
        regularPatients.push(patient);


        string message = fullClinicName + " Patient (Regular): " + firstName + " " + lastName + " was added to the waiting room.\n";
        actionLogGrouped[fullClinicName].push_back(message); // Log by clinic name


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
        string message = "ERROR - " + clinicName + " is full.\n";
        actionLogGrouped[clinicName].push_back(message); // Log by clinic name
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
        string message = "ERROR - Invalid SSN. SSN must be numeric. Operation canceled.\n";
        actionLogGrouped[clinicName].push_back(message); // Log by clinic name
        return;
    }

    // Add patient to the queue
    Patient newPatient = { clinicName, firstName, lastName, SSN };
    patients.push(newPatient);
    regularPatients.push(newPatient);
    patientsAdded.push_back(newPatient);  // Add to the list of patients added

    string message = clinicName + " Patient (Regular): " + firstName + " " + lastName + " was added to the waiting room.\n";
    actionLogGrouped[clinicName].push_back(message); // Log by clinic name
  

    // Check if file is open for appending
    if (!transFile.is_open()) {
        cout << "Error opening transaction file for appending!" << endl;
        return;
    }
  
    // Confirm patient information
    cout << "\nPatient Added: " << firstName << " " << lastName << " [" << SSN << "] to " << clinicName << endl;
    cout << "\nPress any key to return to the clinic menu...";
    cin.ignore();
    cin.get();
}

// Function to add a critical patient to the critical queue
void Clinic::addCriticalPatient(const string& clinicName, ofstream& transFile) {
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

        string message = "ERROR: " + clinicName + " is full. Cannot add more patients.\n";
        actionLogGrouped[clinicName].push_back(message); // Log by clinic name
       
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
        return;
    }

    // Add patient to the critical queue
    Patient criticalPatient = { clinicName, firstName, lastName, SSN };
    criticalPatients.push(criticalPatient);
    patients.push(criticalPatient);
    patientsAdded.push_back(criticalPatient);  // Add to the list of patients added


  // transFile << "SUCCESS: Added Critical patient - " << firstName << " " << lastName << " SSN: " << SSN << endl;
    string message = clinicName + " Patient (Critical): " + firstName + " " + lastName + " was added to the waiting room.\n";
    actionLogGrouped[clinicName].push_back(message); // Log by clinic name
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
            string message = p.clinicName + " Critical Patient:  " + p.firstName + " " + p.lastName
                + " was taken to the operating room.\n";
            actionLogGrouped[clinicName].push_back(message); // Log by clinic name
            
            if (transFile.is_open()) {
            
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
            string message = p.clinicName + " Regular Patient:  " + p.firstName + " " + p.lastName
                + " was taken to the operating room.\n";
            actionLogGrouped[clinicName].push_back(message); // Log by clinic name
            
            if (transFile.is_open()) {
             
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
        string message = "No patients found in " + clinicName + " for operation.\n";
        actionLogGrouped[clinicName].push_back(message); // Log by clinic name
        

    }

}
// Function to cancel a patient
void Clinic::cancelPatient(ofstream& transFile, const string& clinicName, const map<string, Clinic*>& allClinics) {
    string SSN;
    cout << "Enter SSN of the patient to cancel: ";
    cin >> SSN;

    // Search for the patient in regular patients
    bool patientFound = false;
    // Process critical patients first
    queue<Patient> tempCritical;
    while (!criticalPatients.empty()) {
        Patient p = criticalPatients.front();
        criticalPatients.pop();
        if (p.SSN == SSN) {
            if (p.clinicName == clinicName) { // Check if the SSN matches the selected clinic
                patientFound = true;
                cout << p.clinicName << " Patient: " << p.firstName << " " << p.lastName
                    << " was removed from the waiting list.\n";
                string message = p.clinicName + " Patient:  " + p.firstName + " " + p.lastName
                    + " was removed from the waiting list.\n";
                actionLogGrouped[clinicName].push_back(message); // Log by clinic name
               
                if (transFile.is_open()) {
                   

                }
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
        if (p.SSN == SSN) {
            if (p.clinicName == clinicName) { // Check if the SSN matches the selected clinic
                patientFound = true;

                cout << p.clinicName << " Patient: " << p.firstName << " " << p.lastName
                    << " was removed from the waiting list.\n";
                string message = p.clinicName + " Patient:  " + p.firstName + " " + p.lastName
                    + " was removed from the waiting list.\n";
                actionLogGrouped[clinicName].push_back(message); // Log by clinic name
                
                if (transFile.is_open()) {
                   
                }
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
            if (p.SSN == SSN) {
                if (p.clinicName == clinicName) { // Check if the SSN matches the selected clinic

                    patientFound = false;  // Operated patient removed
                }

            }
            else {
                tempPatients.push(p);
            }
        }
        patients = tempPatients;

    }
    else {
        cout << "No patients found in " << clinicName << " to cancel.\n";
        string message = "No patients found in " + clinicName + " to cancel.\n";
        actionLogGrouped[clinicName].push_back(message); // Log by clinic name
       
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
    Clinic clinic; // Create an instance of Clinic class

    while (true) {

        displayClinicMenu();
        cin >> choice;

        // Check if the input is valid
        if (cin.fail()) {
            cin.clear();  // Clear error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Ignore invalid input
            cout << "Invalid input. Please enter a number between 1 and 4.\n";
            continue;  // Prompt the user again for valid input
        }

        switch (choice) {
        case 1:
          
            menu2("Heart Clinic", transactionFile);

            break;
        case 2:
           

            menu2("Pulmonary Clinic", transactionFile);

            break;
        case 3:
            

            menu2("Plastic Surgery Clinic", transactionFile);

            break;
        case 4:
       
            cout << "\nExiting the program..." << endl;
                 

            clinic.logEndOfDayReport(transactionFile);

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

            map<std::string, Clinic*> allClinics;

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
