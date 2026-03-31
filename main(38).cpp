#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>
#include <cstring>

using namespace std;

struct Student {
    int course;
    char group[20];
    char surname[50];
    double averageScore;
};

struct Institute {
    char name[100];
    char faculties[5][50]; 
};

struct Record {
    Institute institute;
    Student student;
};

struct GroupStats {
    char faculty[50];
    char group[20];
    int topStudentsCount;
};

void showMenu();
int getValidatedInt(const string& prompt);
double getValidatedDouble(const string& prompt);
string getFileName();

void addRecord(const string& fileName);
void displayAllRecords(const string& fileName);
void updateRecord(const string& fileName);
void deleteRecord(const string& fileName);

void findFacultiesWithHighGPA(const string& fileName, double minGPA);
void findStudentsByCourseAndGroup(const string& fileName);
void findBestGroup(const string& fileName);

int main() {
    string fileName = getFileName();
    int choice;

    do {
        showMenu();
        choice = getValidatedInt("Your choice: ");

        switch (choice) {
            case 1: addRecord(fileName); break;
            case 2: displayAllRecords(fileName); break;
            case 3: updateRecord(fileName); break;
            case 4: deleteRecord(fileName); break;
            case 5: findFacultiesWithHighGPA(fileName, 3.5); break;
            case 6: findStudentsByCourseAndGroup(fileName); break;
            case 7: findBestGroup(fileName); break;
            case 0: cout << "Exiting program.\n"; break;
            default: cout << "Error: Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}

void showMenu() {
    cout << "\n========== FILE MANAGEMENT MENU ==========" << endl;
    cout << "1. Add new record (append)" << endl;
    cout << "2. Display all records" << endl;
    cout << "3. Update record by index" << endl;
    cout << "4. Delete record by index" << endl;
    cout << "5. Query 1: Faculty and Course (GPA >= 3.5)" << endl;
    cout << "6. Query 2: Surnames by Course and Group" << endl;
    cout << "7. Query 3: Group with most top students" << endl;
    cout << "0. Exit" << endl;
    cout << "==========================================" << endl;
}

string getFileName() {
    string name;
    cout << "Enter binary file name (e.g., data.bin): ";
    cin >> name;
    return name;
}

int getValidatedInt(const string& prompt) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val) return val;
        cout << "Error! Enter an integer.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

double getValidatedDouble(const string& prompt) {
    double val;
    while (true) {
        cout << prompt;
        if (cin >> val) return val;
        cout << "Error! Enter a number (e.g., 4.5).\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

void addRecord(const string& fileName) {
    ofstream file(fileName, ios::binary | ios::app);
    if (!file) {
        cout << "File error!\n";
        return;
    }
    Record r;
    memset(&r, 0, sizeof(Record));

    cin.ignore();
    cout << "Institute name: "; cin.getline(r.institute.name, 100);
    cout << "Faculty name: "; cin.getline(r.institute.faculties[0], 50);
    r.student.course = getValidatedInt("Course (1-6): ");
    cout << "Group: "; cin >> r.student.group;
    cout << "Surname: "; cin >> r.student.surname;
    r.student.averageScore = getValidatedDouble("Average score: ");

    file.write(reinterpret_cast<char*>(&r), sizeof(Record));
    file.close();
    cout << "Record added successfully.\n";
}

void displayAllRecords(const string& fileName) {
    ifstream file(fileName, ios::binary);
    if (!file) {
        cout << "File is empty or does not exist.\n";
        return;
    }

    Record r;
    int i = 0;
    cout << "\n" << left << setw(3) << "#" << setw(15) << "Inst." 
         << setw(15) << "Faculty" << setw(8) << "Course" << setw(10) << "Group" 
         << setw(15) << "Surname" << "GPA" << endl;
    cout << string(75, '-') << endl;

    while (file.read(reinterpret_cast<char*>(&r), sizeof(Record))) {
        cout << left << setw(3) << i++ 
             << setw(15) << r.institute.name 
             << setw(15) << r.institute.faculties[0] 
             << setw(8) << r.student.course 
             << setw(10) << r.student.group 
             << setw(15) << r.student.surname 
             << r.student.averageScore << endl;
    }
    file.close();
}

void updateRecord(const string& fileName) {
    int index = getValidatedInt("Enter record index to update: ");
    fstream file(fileName, ios::binary | ios::in | ios::out);
    
    if (!file) return;

    file.seekg(0, ios::end);
    long fileSize = file.tellg();
    int totalRecords = fileSize / sizeof(Record);

    if (index < 0 || index >= totalRecords) {
        cout << "Index out of range!\n";
        file.close();
        return;
    }

    Record r;
    memset(&r, 0, sizeof(Record));
    cout << "--- Enter New Data ---\n";
    cin.ignore();
    cout << "Institute: "; cin.getline(r.institute.name, 100);
    cout << "Faculty: "; cin.getline(r.institute.faculties[0], 50);
    r.student.course = getValidatedInt("Course: ");
    cout << "Group: "; cin >> r.student.group;
    cout << "Surname: "; cin >> r.student.surname;
    r.student.averageScore = getValidatedDouble("GPA: ");

    file.seekp(index * sizeof(Record));
    file.write(reinterpret_cast<char*>(&r), sizeof(Record));
    file.close();
    cout << "Record updated.\n";
}

void deleteRecord(const string& fileName) {
    int index = getValidatedInt("Enter record index to delete: ");
    ifstream file(fileName, ios::binary);
    if (!file) return;

    ofstream temp("temp.bin", ios::binary);
    Record r;
    int current = 0;
    bool found = false;

    while (file.read(reinterpret_cast<char*>(&r), sizeof(Record))) {
        if (current != index) {
            temp.write(reinterpret_cast<char*>(&r), sizeof(Record));
        } else {
            found = true;
        }
        current++;
    }

    file.close();
    temp.close();

    remove(fileName.c_str());
    rename("temp.bin", fileName.c_str());

    if (found) cout << "Record deleted.\n";
    else cout << "Record not found.\n";
}

void findFacultiesWithHighGPA(const string& fileName, double minGPA) {
    ifstream file(fileName, ios::binary);
    if (!file) return;

    Record r;
    bool found = false;
    cout << "\nResults (GPA >= " << minGPA << "):\n";
    while (file.read(reinterpret_cast<char*>(&r), sizeof(Record))) {
        if (r.student.averageScore >= minGPA) {
            cout << "Faculty: " << r.institute.faculties[0] 
                 << ", Course: " << r.student.course << " (Surname: " << r.student.surname << ")\n";
            found = true;
        }
    }
    if (!found) cout << "No records found.\n";
    file.close();
}

void findStudentsByCourseAndGroup(const string& fileName) {
    int course = getValidatedInt("Enter course: ");
    string group;
    cout << "Enter group name: ";
    cin >> group;

    ifstream file(fileName, ios::binary);
    if (!file) return;

    Record r;
    bool found = false;
    cout << "\nStudents in course " << course << " group " << group << ":\n";
    while (file.read(reinterpret_cast<char*>(&r), sizeof(Record))) {
        if (r.student.course == course && group == r.student.group) {
            cout << "- " << r.student.surname << endl;
            found = true;
        }
    }
    if (!found) cout << "No matching students found.\n";
    file.close();
}

void findBestGroup(const string& fileName) {
    ifstream file(fileName, ios::binary);
    if (!file) return;

    vector<GroupStats> stats;
    Record r;

    while (file.read(reinterpret_cast<char*>(&r), sizeof(Record))) {
        if (r.student.averageScore >= 4.5) {
            bool found = false;
            for (auto& s : stats) {
                if (strcmp(s.group, r.student.group) == 0) {
                    s.topStudentsCount++;
                    found = true;
                    break;
                }
            }
            if (!found) {
                GroupStats gs;
                strcpy(gs.faculty, r.institute.faculties[0]);
                strcpy(gs.group, r.student.group);
                gs.topStudentsCount = 1;
                stats.push_back(gs);
            }
        }
    }
    file.close();

    if (stats.empty()) {
        cout << "\nNo honor students found.\n";
        return;
    }

    int maxIdx = 0;
    for (int i = 1; i < (int)stats.size(); i++) {
        if (stats[i].topStudentsCount > stats[maxIdx].topStudentsCount) {
            maxIdx = i;
        }
    }

    cout << "\nGroup with the most honor students:\n";
    cout << "Faculty: " << stats[maxIdx].faculty << endl;
    cout << "Group: " << stats[maxIdx].group << endl;
    cout << "Count: " << stats[maxIdx].topStudentsCount << endl;
}
