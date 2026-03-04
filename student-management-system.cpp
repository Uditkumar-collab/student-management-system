#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>

using namespace std;

class Student {
public:
    int id;
    string name;
    int age;
    string course;

    void input() {
        cout << "Enter ID(only number): ";
        cin >> id;
        cin.ignore();

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Age: ";
        cin >> age;
        cin.ignore();

        cout << "Enter Course: ";
        getline(cin, course);
    }

    void display() const {
        cout << left << setw(10) << id
             << setw(20) << name
             << setw(10) << age
             << setw(15) << course << endl;
    }

    string toFileString() const {
        return to_string(id) + "|" + name + "|" + 
               to_string(age) + "|" + course;
    }
};

vector<Student> students;

// Load data from file
void loadFromFile() {
    ifstream file("students.txt");
    if (!file) return;

    string line;
    while (getline(file, line)) {
        Student s;
        size_t pos = 0;

        pos = line.find("|");
        s.id = stoi(line.substr(0, pos));
        line.erase(0, pos + 1);

        pos = line.find("|");
        s.name = line.substr(0, pos);
        line.erase(0, pos + 1);

        pos = line.find("|");
        s.age = stoi(line.substr(0, pos));
        line.erase(0, pos + 1);

        s.course = line;

        students.push_back(s);
    }
    file.close();
}

//  Save data to file
void saveToFile() {
    ofstream file("students.txt");
    for (const auto& s : students) {
        file << s.toFileString() << endl;
    }
    file.close();
}

//  Add Student
void addStudent() {
    Student s;
    s.input();
    students.push_back(s);
    saveToFile();
    cout << "Student Added Successfully!\n";
}

// Display All Students
void displayStudents() {
    if (students.empty()) {
        cout << "No Records Found.\n";
        return;
    }

    cout << left << setw(10) << "ID"
         << setw(20) << "Name"
         << setw(10) << "Age"
         << setw(15) << "Course" << endl;

    cout << "-----------------------------------------------------\n";

    for (const auto& s : students) {
        s.display();
    }
}

// Search Student
void searchStudent() {
    int searchId;
    cout << "Enter ID to Search: ";
    cin >> searchId;

    for (const auto& s : students) {
        if (s.id == searchId) {
            cout << "\nStudent Found:\n";
            s.display();
            return;
        }
    }
    cout << "Student Not Found.\n";
}

//  Delete Student
void deleteStudent() {
    int deleteId;
    cout << "Enter ID to Delete: ";
    cin >> deleteId;

    for (auto it = students.begin(); it != students.end(); ++it) {
        if (it->id == deleteId) {
            students.erase(it);
            saveToFile();
            cout << "Student Deleted Successfully!\n";
            return;
        }
    }
    cout << "Student Not Found.\n";
}

// Update Student
void updateStudent() {
    int updateId;
    cout << "Enter ID to Update: ";
    cin >> updateId;
    cin.ignore();

    for (auto& s : students) {
        if (s.id == updateId) {
            cout << "Enter New Name: ";
            getline(cin, s.name);

            cout << "Enter New Age: ";
            cin >> s.age;
            cin.ignore();

            cout << "Enter New Course: ";
            getline(cin, s.course);

            saveToFile();
            cout << "Student Updated Successfully!\n";
            return;
        }
    }
    cout << "Student Not Found.\n";
}

// Menu
void menu() {
    int choice;

    do {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: cout << "Exiting Program...\n"; break;
            default: cout << "Invalid Choice!\n";
        }

    } while (choice != 6);
}

int main() {
    loadFromFile();
    menu();
    return 0;
}