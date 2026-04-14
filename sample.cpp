// ...existing code...
#include <iostream>
#include <string>
#include <limits>
#include <iomanip>
#include <algorithm>
using namespace std;

struct Student {
    int roll;
    string name;
    float marks;
    Student* next;
};

// Head pointer for linked list
Student* head = NULL;

// Function to free all nodes
void freeList() {
    Student* cur = head;
    while (cur) {
        Student* nxt = cur->next;
        delete cur;
        cur = nxt;
    }
    head = NULL;
}

// Function to add a new student
void addStudent() {
    Student* newStudent = new Student();

    cout << "\nEnter Roll Number: ";
    if (!(cin >> newStudent->roll)) {
        cout << "\nInvalid roll number input!\n";
        delete newStudent;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    // consume leftover newline before getline
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    // Check for duplicate roll
    for (Student* t = head; t != NULL; t = t->next) {
        if (t->roll == newStudent->roll) {
            cout << "\n❌ Roll number already exists. Aborting add.\n";
            delete newStudent;
            return;
        }
    }

    cout << "Enter Name: ";
    getline(cin, newStudent->name);
    if (newStudent->name.empty()) {
        newStudent->name = "N/A";
    }

    cout << "Enter Marks (0-100): ";
    if (!(cin >> newStudent->marks)) {
        cout << "\nInvalid marks input!\n";
        delete newStudent;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }
    if (newStudent->marks < 0.0f || newStudent->marks > 100.0f) {
        cout << "\nMarks must be between 0 and 100. Aborting add.\n";
        delete newStudent;
        return;
    }

    newStudent->next = NULL;

    if (head == NULL) {
        head = newStudent;
    } else {
        Student* temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newStudent;
    }
    cout << "\n✅ Student Added Successfully!\n";
}

// Function to display all students
void displayStudents() {
    if (head == NULL) {
        cout << "\nNo records found!\n";
        return;
    }

    Student* temp = head;
    cout << "\n--- Student Records ---\n";
    cout << left << setw(8) << "Roll" << setw(25) << "Name" << setw(8) << "Marks" << '\n';
    while (temp != NULL) {
        cout << left << setw(8) << temp->roll << setw(25) << temp->name << setw(8) << fixed << setprecision(2) << temp->marks << endl;
        temp = temp->next;
    }
}

// Function to search student by roll number
void searchStudent() {
    if (head == NULL) {
        cout << "\nNo records to search!\n";
        return;
    }

    int roll;
    cout << "\nEnter Roll Number to Search: ";
    if (!(cin >> roll)) {
        cout << "\nInvalid input!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    Student* temp = head;
    while (temp != NULL) {
        if (temp->roll == roll) {
            cout << "\nRecord Found!\n";
            cout << "Roll: " << temp->roll << "\nName: " << temp->name << "\nMarks: " << fixed << setprecision(2) << temp->marks << endl;
            return;
        }
        temp = temp->next;
    }
    cout << "\n❌ Record Not Found!\n";
}

// Function to delete a student by roll number
void deleteStudent() {
    if (head == NULL) {
        cout << "\nNo records to delete!\n";
        return;
    }

    int roll;
    cout << "\nEnter Roll Number to Delete: ";
    if (!(cin >> roll)) {
        cout << "\nInvalid input!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return;
    }

    Student* temp = head;
    Student* prev = NULL;

    if (head->roll == roll) {
        head = head->next;
        delete temp;
        cout << "\n✅ Record Deleted Successfully!\n";
        return;
    }

    while (temp != NULL && temp->roll != roll) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        cout << "\n❌ Record Not Found!\n";
        return;
    }

    prev->next = temp->next;
    delete temp;
    cout << "\n✅ Record Deleted Successfully!\n";
}

// Function to sort records by marks
void sortStudents() {
    if (head == NULL || head->next == NULL) {
        cout << "\nNot enough records to sort!\n";
        return;
    }

    for (Student* i = head; i->next != NULL; i = i->next) {
        for (Student* j = i->next; j != NULL; j = j->next) {
            if (i->marks < j->marks) {
                swap(i->roll, j->roll);
                swap(i->name, j->name);
                swap(i->marks, j->marks);
            }
        }
    }

    cout << "\n✅ Records Sorted by Marks (High to Low)\n";
}

int main() {
    int choice;

    do {
        cout << "\n===== Student Record Management System =====";
        cout << "\n1. Add Student";
        cout << "\n2. Display All Students";
        cout << "\n3. Search Student";
        cout << "\n4. Delete Student";
        cout << "\n5. Sort Students by Marks";
        cout << "\n6. Exit";
        cout << "\nEnter your choice: ";
        if (!(cin >> choice)) {
            cout << "\nInvalid input! Please enter a number between 1 and 6.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: deleteStudent(); break;
            case 5: sortStudents(); break;
            case 6:
                cout << "\nExiting Program...";
                freeList();
                break;
            default: cout << "\nInvalid Choice! Try again.\n";
        }

    } while (choice != 6);
    return 0;
}
