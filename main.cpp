#include <iostream>
#include <string>
using namespace std;

class Person {
private:
    string name;
    int age;
    string email;

public:
    Person(string n, int a, string e) {
        name = n;
        age = a;
        email = e;
    }

    Person() {
        name = "";
        age = 0;
        email = "";
    }

    string getName() {
        return name;
    }

    int getAge() {
        return age;
    }

    string getEmail() {
        return email;
    }

    void setName(string n) {
        if (!n.empty()) {
            name = n;
        } else {
            cout << "Invalid name!" << endl;
        }
    }

    void setAge(int a) {
        if (a > 0) {
            age = a;
        } else {
            cout << "Age must be positive!" << endl;
        }
    }

    void setEmail(string e) {
        email = e;
    }

    virtual void displayInfo() {
        cout << "Name: " << name << endl;
        cout << "Age: " << age << endl;
        cout << "Email: " << email << endl;
    }
};

class Student : public Person {
private:
    string studentId;
    string course;
    double gpa;
    string subjects[5];
    int subjectCount;

public:
    Student(string n, int a, string e, string id, string c, double g)
        : Person(n, a, e) {
        studentId = id;
        course = c;
        gpa = g;
        subjectCount = 0;
    }

    Student() : Person() {
        studentId = "";
        course = "";
        gpa = 0.0;
        subjectCount = 0;
    }

    string getStudentId() {
        return studentId;
    }

    string getCourse() {
        return course;
    }

    double getGpa() {
        return gpa;
    }

    void setStudentId(string id) {
        studentId = id;
    }

    void setCourse(string c) {
        course = c;
    }

    void setGpa(double g) {
        if (g >= 0.0 && g <= 4.0) {
            gpa = g;
        } else {
            cout << "GPA must be between 0.0 and 4.0!" << endl;
        }
    }

    void addSubject(string subject) {
        if (subjectCount < 5) {
            subjects[subjectCount] = subject;
            subjectCount++;
            cout << "Subject added successfully!" << endl;
        } else {
            cout << "Cannot add more subjects. Maximum 5 subjects allowed." << endl;
        }
    }

    void displaySubjects() {
        if (subjectCount == 0) {
            cout << "No subjects enrolled." << endl;
            return;
        }

        cout << "Enrolled Subjects:" << endl;
        for (int i = 0; i < subjectCount; i++) {
            cout << "  " << (i + 1) << ". " << subjects[i] << endl;
        }
    }

    void displayInfo() {
        cout << "\n=== STUDENT INFORMATION ===" << endl;
        Person::displayInfo();
        cout << "Student ID: " << studentId << endl;
        cout << "Course: " << course << endl;
        cout << "GPA: " << gpa << endl;
        displaySubjects();
        cout << "=========================" << endl;
    }

    void updateGpa(double newGpa) {
        if (newGpa >= 0.0 && newGpa <= 4.0) {
            gpa = newGpa;
            cout << "GPA updated successfully!" << endl;
        } else {
            cout << "Invalid GPA! Must be between 0.0 and 4.0" << endl;
        }
    }
};

class Teacher : public Person {
private:
    string employeeId;
    string department;
    double salary;

public:
    Teacher(string n, int a, string e, string empId, string dept, double sal)
        : Person(n, a, e) {
        employeeId = empId;
        department = dept;
        salary = sal;
    }

    string getEmployeeId() {
        return employeeId;
    }

    string getDepartment() {
        return department;
    }

    double getSalary() {
        return salary;
    }

    void displayInfo() {
        cout << "\n=== TEACHER INFORMATION ===" << endl;
        Person::displayInfo();
        cout << "Employee ID: " << employeeId << endl;
        cout << "Department: " << department << endl;
        cout << "Salary: $" << salary << endl;
        cout << "=========================" << endl;
    }
};

class StudentManagementSystem {
private:
    Student students[10];
    int studentCount;

public:
    StudentManagementSystem() {
        studentCount = 0;
    }

    void addStudent() {
        if (studentCount >= 10) {
            cout << "Cannot add more students. Maximum 10 students allowed." << endl;
            return;
        }

        string name, email, id, course;
        int age;
        double gpa;

        cout << "\n=== ADD NEW STUDENT ===" << endl;
        cout << "Enter name: ";
        cin.ignore();
        getline(cin, name);

        cout << "Enter age: ";
        cin >> age;

        cout << "Enter email: ";
        cin >> email;

        cout << "Enter student ID: ";
        cin >> id;

        cout << "Enter course: ";
        cin.ignore();
        getline(cin, course);

        cout << "Enter GPA (0.0-4.0): ";
        cin >> gpa;

        students[studentCount] = Student(name, age, email, id, course, gpa);
        studentCount++;

        cout << "Student added successfully!" << endl;
    }

    void displayAllStudents() {
        if (studentCount == 0) {
            cout << "No students in the system." << endl;
            return;
        }

        cout << "\n=== ALL STUDENTS ===" << endl;
        for (int i = 0; i < studentCount; i++) {
            cout << "\nStudent " << (i + 1) << ":" << endl;
            students[i].displayInfo();
        }
    }

    void searchStudent() {
        if (studentCount == 0) {
            cout << "No students in the system." << endl;
            return;
        }

        string searchId;
        cout << "Enter student ID to search: ";
        cin >> searchId;

        bool found = false;
        for (int i = 0; i < studentCount; i++) {
            if (students[i].getStudentId() == searchId) {
                cout << "\nStudent found:" << endl;
                students[i].displayInfo();
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "Student not found." << endl;
        }
    }

    void updateStudentGpa() {
        if (studentCount == 0) {
            cout << "No students in the system." << endl;
            return;
        }

        string searchId;
        double newGpa;

        cout << "Enter student ID: ";
        cin >> searchId;

        bool found = false;
        for (int i = 0; i < studentCount; i++) {
            if (students[i].getStudentId() == searchId) {
                cout << "Current GPA: " << students[i].getGpa() << endl;
                cout << "Enter new GPA: ";
                cin >> newGpa;
                students[i].updateGpa(newGpa);
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "Student not found." << endl;
        }
    }
};

void displayMenu() {
    cout << "\n=== STUDENT MANAGEMENT SYSTEM ===" << endl;
    cout << "1. Add New Student" << endl;
    cout << "2. Display All Students" << endl;
    cout << "3. Search Student by ID" << endl;
    cout << "4. Update Student GPA" << endl;
    cout << "5. Exit" << endl;
    cout << "=================================" << endl;
    cout << "Enter your choice: ";
}

int main() {
    StudentManagementSystem sms;
    int choice;

    cout << "Creating sample students..." << endl;
    Student student1("John Doe", 20, "john@email.com", "S001", "Computer Science", 3.5);
    Student student2("Jane Smith", 19, "jane@email.com", "S002", "Mathematics", 3.8);

    student1.addSubject("Programming");
    student1.addSubject("Data Structures");
    student2.addSubject("Calculus");
    student2.addSubject("Statistics");

    student1.displayInfo();
    student2.displayInfo();

    Person* person1 = &student1;  // Base class pointer to derived object
    person1->displayInfo();       // Calls Student's displayInfo()

    Teacher teacher1("Dr. Wilson", 45, "wilson@uni.com", "T001", "CS Department", 50000);
    Person* person2 = &teacher1;  // Base class pointer to Teacher object
    person2->displayInfo();       // Calls Teacher's displayInfo()

    do {
        displayMenu();
        cin >> choice;

        switch (choice) {
            case 1:
                sms.addStudent();
                break;
            case 2:
                sms.displayAllStudents();
                break;
            case 3:
                sms.searchStudent();
                break;
            case 4:
                sms.updateStudentGpa();
                break;
            case 5:
                cout << "Thank you for using the system!" << endl;
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    } while (choice != 5);

    return 0;
}