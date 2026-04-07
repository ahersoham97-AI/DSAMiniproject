#include <iostream>
#include <string>
using namespace std;

struct Student {
    int roll;
    string name;
    float marks;
    Student* next;
};

// Head pointer for linked list
Student* head = NULL;

// Function to add a new student
void addStudent() {
    Student* newStudent = new Student();
    cout << "\nEnter Roll Number: ";
    cin >> newStudent->roll;
    cout << "Enter Name: ";
    cin.ignore();
    getline(cin, newStudent->name);
    cout << "Enter Marks: ";
    cin >> newStudent->marks;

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
    cout << "Roll\tName\t\tMarks\n";
    while (temp != NULL) {
        cout << temp->roll << "\t" << temp->name << "\t\t" << temp->marks << endl;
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
    cin >> roll;

    Student* temp = head;
    while (temp != NULL) {
        if (temp->roll == roll) {
            cout << "\nRecord Found!\n";
            cout << "Roll: " << temp->roll << "\nName: " << temp->name << "\nMarks: " << temp->marks << endl;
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
    cin >> roll;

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
        cin >> choice;

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: deleteStudent(); break;
            case 5: sortStudents(); break;
            case 6: cout << "\nExiting Program..."; break;
            default: cout << "\nInvalid Choice! Try again.\n";
        }

    } while (choice != 6);
    return 0;
}