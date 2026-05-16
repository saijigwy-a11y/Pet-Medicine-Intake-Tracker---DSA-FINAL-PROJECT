#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ctime>
using namespace std;

// i used global variables because its easier
vector<string> petNames;
vector<string> petAges;

vector<string> schedPet;
vector<string> schedMed;
vector<string> schedFreq;

vector<string> intakePet;
vector<string> intakeMed;
vector<string> intakeDate;
vector<string> intakeGiver;

string getToday() {
    time_t t = time(0);
    tm* now = localtime(&t);
    char buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d", now);
    return string(buf);
}

string getNow() {
    time_t t = time(0);
    tm* now = localtime(&t);
    char buf[30];
    strftime(buf, sizeof(buf), "%Y-%m-%d %I:%M %p", now);
    return string(buf);
}

void saveData() {
    ofstream file("pets_data.txt");
    if (!file) {
        cout << "ERROR: cant save file!\n";
        return;
    }

    // save pets
    for (int i = 0; i < petNames.size(); i++) {
        file << "PET\n";
        file << petNames[i] << "\n";
        file << petAges[i] << "\n";
        file << "END\n";
    }

    // save schedules
    for (int i = 0; i < schedPet.size(); i++) {
        file << "SCHEDULE\n";
        file << schedPet[i] << "\n";
        file << schedMed[i] << "\n";
        file << schedFreq[i] << "\n";
        file << "END\n";
    }

    // save intakes
    for (int i = 0; i < intakePet.size(); i++) {
        file << "INTAKE\n";
        file << intakePet[i] << "\n";
        file << intakeMed[i] << "\n";
        file << intakeDate[i] << "\n";
        file << intakeGiver[i] << "\n";
        file << "END\n";
    }

    file.close();
}

void loadData() {
    ifstream file("pets_data.txt");
    if (!file) {
        return; // no file yet thats ok
    }

    string line;
    while (getline(file, line)) {
        if (line == "PET") {
            string name, age;
            getline(file, name);
            getline(file, age);
            getline(file, line); // END
            petNames.push_back(name);
            petAges.push_back(age);
        }
        else if (line == "SCHEDULE") {
            string pet, med, freq;
            getline(file, pet);
            getline(file, med);
            getline(file, freq);
            getline(file, line); // END
            schedPet.push_back(pet);
            schedMed.push_back(med);
            schedFreq.push_back(freq);
        }
        else if (line == "INTAKE") {
            string pet, med, date, giver;
            getline(file, pet);
            getline(file, med);
            getline(file, date);
            getline(file, giver);
            getline(file, line); // END
            intakePet.push_back(pet);
            intakeMed.push_back(med);
            intakeDate.push_back(date);
            intakeGiver.push_back(giver);
        }
    }
    file.close();
}

// count how many times a pet got a medicine today
int countDosesToday(string pet, string med) {
    int count = 0;
    string today = getToday();
    for (int i = 0; i < intakePet.size(); i++) {
        if (intakePet[i] == pet && intakeMed[i] == med) {
            // check if date starts with today
            if (intakeDate[i].substr(0, 10) == today) {
                count++;
            }
        }
    }
    return count;
}

void showDashboard() {
    cout << "\n====================================\n";
    cout << "   PAWS AND PILLS - Dashboard\n";
    cout << "====================================\n";
    cout << "Pets: " << petNames.size() << "\n";
    cout << "Schedules: " << schedPet.size() << "\n";
    cout << "Intake logs: " << intakePet.size() << "\n";
    cout << "\nToday is: " << getToday() << "\n";
    cout << "\n--- Medication Status Today ---\n";

    if (schedPet.size() == 0) {
        cout << "No schedules yet.\n";
    } else {
        for (int i = 0; i < schedPet.size(); i++) {
            int needed = 1;
            if (schedFreq[i] == "Twice a day") {
                needed = 2;
            }
            int given = countDosesToday(schedPet[i], schedMed[i]);
            string status;
            if (given >= needed) {
                status = "DONE";
            } else {
                status = "PENDING";
            }
            cout << schedPet[i] << " - " << schedMed[i] << " (" << schedFreq[i] << "): ";
            cout << status << " (" << given << "/" << needed << ")\n";
        }
    }
    cout << "====================================\n";
}

void addPet() {
    cout << "\n--- Add New Pet ---\n";
    string name, age;

    cout << "Pet name: ";
    getline(cin, name);
    if (name.empty()) {
        cout << "Name cant be empty!\n";
        return;
    }

    cout << "Age: ";
    getline(cin, age);
    if (age.empty()) {
        cout << "Age cant be empty!\n";
        return;
    }

    petNames.push_back(name);
    petAges.push_back(age);
    saveData();
    cout << name << " added!\n";
}

void showPets() {
    cout << "\n--- Your Pets ---\n";
    if (petNames.size() == 0) {
        cout << "No pets yet. Add one first!\n";
        return;
    }
    for (int i = 0; i < petNames.size(); i++) {
        cout << i+1 << ". " << petNames[i] << " (Age: " << petAges[i] << ")\n";
    }
}

void addSchedule() {
    if (petNames.size() == 0) {
        cout << "Add a pet first!\n";
        return;
    }

    cout << "\n--- Add Schedule ---\n";
    showPets();
    cout << "Choose pet number: ";
    string input;
    getline(cin, input);
    int petNum = stoi(input) - 1;
    if (petNum < 0 || petNum >= petNames.size()) {
        cout << "Invalid number\n";
        return;
    }

    string med;
    cout << "Medicine name: ";
    getline(cin, med);
    if (med.empty()) {
        cout << "Medicine name cant be empty!\n";
        return;
    }

    // check if already exists
    for (int i = 0; i < schedPet.size(); i++) {
        if (schedPet[i] == petNames[petNum] && schedMed[i] == med) {
            cout << "That schedule already exists!\n";
            return;
        }
    }

    cout << "Frequency:\n";
    cout << "1. Once a day\n";
    cout << "2. Twice a day\n";
    cout << "3. Every other day\n";
    cout << "Choose: ";
    string freqInput;
    getline(cin, freqInput);
    int freqNum = stoi(freqInput);
    string freq;
    if (freqNum == 1) freq = "Once a day";
    else if (freqNum == 2) freq = "Twice a day";
    else if (freqNum == 3) freq = "Every other day";
    else {
        cout << "Invalid choice\n";
        return;
    }

    schedPet.push_back(petNames[petNum]);
    schedMed.push_back(med);
    schedFreq.push_back(freq);
    saveData();
    cout << "Schedule added!\n";
}

void showSchedules() {
    cout << "\n--- Schedules ---\n";
    if (schedPet.size() == 0) {
        cout << "No schedules yet.\n";
        return;
    }
    for (int i = 0; i < schedPet.size(); i++) {
        cout << i+1 << ". " << schedPet[i] << " - " << schedMed[i] << " - " << schedFreq[i] << "\n";
    }
}

void deleteSchedule() {
    showSchedules();
    if (schedPet.size() == 0) return;

    cout << "Enter number to delete (0 to cancel): ";
    string input;
    getline(cin, input);
    int num = stoi(input) - 1;
    if (num < 0 || num >= schedPet.size()) {
        cout << "Cancelled.\n";
        return;
    }

    cout << "Delete " << schedPet[num] << " / " << schedMed[num] << "? (y/n): ";
    string confirm;
    getline(cin, confirm);
    if (confirm == "y" || confirm == "Y") {
        schedPet.erase(schedPet.begin() + num);
        schedMed.erase(schedMed.begin() + num);
        schedFreq.erase(schedFreq.begin() + num);
        saveData();
        cout << "Deleted!\n";
    } else {
        cout << "Cancelled.\n";
    }
}

void recordIntake() {
    if (petNames.size() == 0) {
        cout << "Add a pet first!\n";
        return;
    }

    cout << "\n--- Record Medicine Given ---\n";
    showPets();
    cout << "Choose pet number: ";
    string input;
    getline(cin, input);
    int petNum = stoi(input) - 1;
    if (petNum < 0 || petNum >= petNames.size()) {
        cout << "Invalid number\n";
        return;
    }

    string myPet = petNames[petNum];

    // find meds for this pet
    vector<string> myMeds;
    for (int i = 0; i < schedPet.size(); i++) {
        if (schedPet[i] == myPet) {
            myMeds.push_back(schedMed[i]);
        }
    }

    if (myMeds.size() == 0) {
        cout << "No medicines scheduled for " << myPet << "\n";
        return;
    }

    cout << "Medicines:\n";
    for (int i = 0; i < myMeds.size(); i++) {
        cout << i+1 << ". " << myMeds[i] << "\n";
    }
    cout << "Choose medicine: ";
    string medInput;
    getline(cin, medInput);
    int medNum = stoi(medInput) - 1;
    if (medNum < 0 || medNum >= myMeds.size()) {
        cout << "Invalid number\n";
        return;
    }

    string giver; // used to track who gave the medicine, optional
    cout << "Given by (optional, press enter to skip): ";
    getline(cin, giver);

    intakePet.push_back(myPet);
    intakeMed.push_back(myMeds[medNum]);
    intakeDate.push_back(getNow());
    intakeGiver.push_back(giver);
    saveData();
    cout << "Recorded! " << myPet << " got " << myMeds[medNum] << " at " << getNow() << "\n";
}

int main() {
    loadData();

    cout << "\n====================================\n";
    cout << "   PAWS AND PILLS\n";
    cout << "   Pet Medication Tracker\n";
    cout << "====================================\n";

    while (true) {
        cout << "\nMAIN MENU\n";
        cout << "1. Dashboard\n";
        cout << "2. Add Pet\n";
        cout << "3. View Schedules\n";
        cout << "4. Add Schedule\n";
        cout << "5. Delete Schedule\n";
        cout << "6. Record Medicine Given\n";
        cout << "7. Exit\n";
        cout << "Choice: ";

        string input;
        getline(cin, input);
        int choice;
        try {
            choice = stoi(input);
        } catch (...) {
            cout << "Please enter a number!\n";
            continue;
        }

        if (choice == 1) showDashboard();
        else if (choice == 2) addPet();
        else if (choice == 3) showSchedules();
        else if (choice == 4) addSchedule();
        else if (choice == 5) deleteSchedule();
        else if (choice == 6) recordIntake();
        else if (choice == 7) {
            cout << "Bye! Keep your pets healthy :)\n";
            break;
        } else {
            cout << "Invalid choice, try again\n";
        }
    }

    return 0;
}