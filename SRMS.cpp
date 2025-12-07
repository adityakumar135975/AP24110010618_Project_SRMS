#include <iostream>
#include <limits>
#include <string>
#include <vector>
using namespace std;

const string ADMIN_PASSWORD = "srm123";

struct Student {
    long long enrol;
    string name;
    float attendance;
    float cgpa;
};

void wait() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // flush buffer
    cout << "Press Enter to continue...";
    cin.get();
}

void modifyStudent(Student &s) {
    int choice;
    while (true) {
        cout << "\n--- Modify Menu ---\n";
        cout << "1. Modify Name\n";
        cout << "2. Modify Attendance\n";
        cout << "3. Modify CGPA\n";
        cout << "4. Modify All\n";
        cout << "5. Cancel\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input! Please re-enter.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(); // remove leftover newline

        switch(choice) {
            case 1:
                cout << "Enter new Name: ";
                getline(cin, s.name);
                return;
            case 2:
                while (true) {
                    cout << "Enter new Attendance (0–100): ";
                    if (!(cin >> s.attendance)) {
                        cout << "Invalid input! Numbers only.\nRe-enter.\n";
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        continue;
                    }
                    if (s.attendance < 0 || s.attendance > 100) {
                        cout << "Attendance out of range! Must be 0–100.\nRe-enter.\n";
                        continue;
                    }
                    break;
                }
                cin.ignore();
                return;
            case 3:
                while (true) {
                    cout << "Enter new CGPA (0–10): ";
                    if (!(cin >> s.cgpa)) {
                        cout << "Invalid input! Numbers only.\nRe-enter.\n";
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        continue;
                    }
                    if (s.cgpa < 0 || s.cgpa > 10) {
                        cout << "CGPA out of range! Must be 0–10.\nRe-enter.\n";
                        continue;
                    }
                    break;
                }
                cin.ignore();
                return;
            case 4:
                cout << "Enter new Name: ";
                getline(cin, s.name);

                while (true) {
                    cout << "Enter new Attendance (0–100): ";
                    if (!(cin >> s.attendance)) {
                        cout << "Invalid input! Numbers only.\nRe-enter.\n";
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        continue;
                    }
                    if (s.attendance < 0 || s.attendance > 100) {
                        cout << "Attendance out of range! Must be 0–100.\nRe-enter.\n";
                        continue;
                    }
                    break;
                }

                while (true) {
                    cout << "Enter new CGPA (0–10): ";
                    if (!(cin >> s.cgpa)) {
                        cout << "Invalid input! Numbers only.\nRe-enter.\n";
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        continue;
                    }
                    if (s.cgpa < 0 || s.cgpa > 10) {
                        cout << "CGPA out of range! Must be 0–10.\nRe-enter.\n";
                        continue;
                    }
                    break;
                }
                cin.ignore();
                return;
            case 5:
                cout << "Modification cancelled.\n";
                return;
            default:
                cout << "Invalid choice! Re-enter.\n";
        }
    }
}

void displayStudent(const Student &s) {
    cout << "\n--- Student Details ---\n";
    cout << "Enrollment Number: " << s.enrol << "\n";
    cout << "Name: " << s.name << "\n";
    cout << "Attendance: " << s.attendance << "%\n";
    cout << "CGPA: " << s.cgpa << "\n";
    wait();
}

int main() {
    vector<Student> students;
    string pass;
    int choice;

    cout << "Enter Admin Password: ";
    cin >> pass;

    if (pass != ADMIN_PASSWORD) {
        cout << "Incorrect password!\n";
        return 0;
    }

    do {
        cout << "\n--- Admin Menu ---\n";
        cout << "1. Add/Modify Student Record\n";
        cout << "2. Access Student Record\n";
        cout << "3. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input! Please re-enter.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore();

        switch(choice) {
            case 1: {
                long long enrol;
                while (true) {
                    cout << "Enter Enrollment Number: ";
                    if (!(cin >> enrol)) {
                        cout << "Invalid input! Please recheck.\nRe-enter.\n";
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        continue;
                    }

                    bool exists = false;
                    size_t idx = 0;
                    for(size_t i = 0; i < students.size(); i++) {
                        if(students[i].enrol == enrol) {
                            exists = true;
                            idx = i;
                            break;
                        }
                    }

                    if(exists) {
                        char typo;
                        cout << "Enrollment number already exists. Is this a typo? (y/any other key for no): ";
                        cin >> typo;
                        cin.ignore();
                        if(typo == 'y' || typo == 'Y') continue;
                        else {
                            modifyStudent(students[idx]);
                            break;
                        }
                    } else {
                        Student newStudent;
                        newStudent.enrol = enrol;
                        cin.ignore();
                        cout << "Enter Name: ";
                        getline(cin, newStudent.name);

                        while (true) {
                            cout << "Enter Attendance (0–100): ";
                            if (!(cin >> newStudent.attendance)) {
                                cout << "Invalid input! Numbers only.\nRe-enter.\n";
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                continue;
                            }
                            if (newStudent.attendance < 0 || newStudent.attendance > 100) {
                                cout << "Attendance out of range! Must be 0–100.\nRe-enter.\n";
                                continue;
                            }
                            break;
                        }

                        while (true) {
                            cout << "Enter CGPA (0–10): ";
                            if (!(cin >> newStudent.cgpa)) {
                                cout << "Invalid input! Numbers only.\nRe-enter.\n";
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                continue;
                            }
                            if (newStudent.cgpa < 0 || newStudent.cgpa > 10) {
                                cout << "CGPA out of range! Must be 0–10.\nRe-enter.\n";
                                continue;
                            }
                            break;
                        }

                        students.push_back(newStudent);
                        cout << "Student record added successfully!\n";
                        break;
                    }
                }
                break;
            }

            case 2: {
                long long enrol;
                cout << "Enter Enrollment Number to access: ";
                if (!(cin >> enrol)) {
                    cout << "Invalid input! Numbers only.\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    break;
                }
                cin.ignore();

                bool found = false;
                for(auto &s : students) {
                    if(s.enrol == enrol) {
                        displayStudent(s);
                        found = true;
                        break;
                    }
                }

                if(!found) {
                    cout << "No student found with enrollment number " << enrol << ".\n";
                    wait();
                }
                break;
            }

            case 3:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice! Re-enter.\n";
        }

    } while(choice != 3);

    return 0;
}
