#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

class Student {
public:
    int rollNo;
    string name;
    int age;
    string course;
    float marks;

    void input() {
        cout << "Enter Roll Number: ";
        cin >> rollNo;

        cin.ignore();

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Age: ";
        cin >> age;

        cin.ignore();

        cout << "Enter Course: ";
        getline(cin, course);

        cout << "Enter Marks: ";
        cin >> marks;
    }
};

void addStudent() {
    Student s;

    ofstream file("students.txt", ios::app);

    s.input();

    file << s.rollNo << ","
         << s.name << ","
         << s.age << ","
         << s.course << ","
         << s.marks << endl;

    file.close();

    cout << "\nStudent Added Successfully!\n";
}

void displayStudents() {
    ifstream file("students.txt");

    string line;

    cout << "\n===== Student Records =====\n";

    while (getline(file, line)) {
        stringstream ss(line);

        string roll, name, age, course, marks;

        getline(ss, roll, ',');
        getline(ss, name, ',');
        getline(ss, age, ',');
        getline(ss, course, ',');
        getline(ss, marks, ',');

        cout << "\nRoll No: " << roll;
        cout << "\nName: " << name;
        cout << "\nAge: " << age;
        cout << "\nCourse: " << course;
        cout << "\nMarks: " << marks << endl;
    }

    file.close();
}

void searchStudent() {
    ifstream file("students.txt");

    int roll;
    bool found = false;

    cout << "Enter Roll Number to Search: ";
    cin >> roll;

    string line;

    while (getline(file, line)) {
        stringstream ss(line);

        string r, name, age, course, marks;

        getline(ss, r, ',');
        getline(ss, name, ',');
        getline(ss, age, ',');
        getline(ss, course, ',');
        getline(ss, marks, ',');

        if (stoi(r) == roll) {
            cout << "\nStudent Found!\n";

            cout << "Roll No: " << r << endl;
            cout << "Name: " << name << endl;
            cout << "Age: " << age << endl;
            cout << "Course: " << course << endl;
            cout << "Marks: " << marks << endl;

            found = true;
            break;
        }
    }

    if (!found) {
        cout << "\nStudent Not Found!\n";
    }

    file.close();
}

void deleteStudent() {
    ifstream file("students.txt");
    ofstream temp("temp.txt");

    int roll;
    bool found = false;

    cout << "Enter Roll Number to Delete: ";
    cin >> roll;

    string line;

    while (getline(file, line)) {
        stringstream ss(line);

        string r;

        getline(ss, r, ',');

        if (stoi(r) != roll) {
            temp << line << endl;
        } else {
            found = true;
        }
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "\nStudent Deleted Successfully!\n";
    else
        cout << "\nStudent Not Found!\n";
}
void updateStudent() {
    ifstream file("students.txt");
    ofstream temp("temp.txt");

    int roll;
    bool found = false;

    cout << "Enter Roll Number to Update: ";
    cin >> roll;

    string line;

    while (getline(file, line)) {
        stringstream ss(line);

        string r, name, age, course, marks;

        getline(ss, r, ',');
        getline(ss, name, ',');
        getline(ss, age, ',');
        getline(ss, course, ',');
        getline(ss, marks, ',');

        if (stoi(r) == roll) {
            found = true;

            Student s;

            cout << "\nEnter New Details\n";

            s.input();

            temp << s.rollNo << ","
                 << s.name << ","
                 << s.age << ","
                 << s.course << ","
                 << s.marks << endl;
        }
        else {
            temp << line << endl;
        }
    }

    file.close();
    temp.close();

    remove("students.txt");
    rename("temp.txt", "students.txt");

    if (found)
        cout << "\nStudent Updated Successfully!\n";
    else
        cout << "\nStudent Not Found!\n";
}

int main() {
    int choice;

    do {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Update Student\n";
        cout << "6. Exit\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            addStudent();
            break;

        case 2:
            displayStudents();
            break;

        case 3:
            searchStudent();
            break;

        case 4:
            deleteStudent();
            break;

        case 5:
            updateStudent();
            break;

        case 6:
            cout << "\nExiting Program...\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}