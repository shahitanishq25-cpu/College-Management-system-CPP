#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <limits>
using namespace std;

/* =========================================================
   COLLEGE MANAGEMENT SYSTEM
   Concepts Used:
   - Classes and Objects
   - Inheritance
   - Encapsulation
   - Constructors
   - File Handling
   - Function Overloading
   - Searching
   - Updating
   - Deleting Records
   ========================================================= */

// ---------------------------------------------------------
// BASE CLASS
// ---------------------------------------------------------
class Person
{
protected:
    int id;
    char name[50];
    char phone[20];
    char email[50];

public:
    Person()
    {
        id = 0;
        strcpy(name, "");
        strcpy(phone, "");
        strcpy(email, "");
    }

    void inputPerson()
    {
        cout << "Enter ID: ";
        cin >> id;
        cin.ignore();

        cout << "Enter Name: ";
        cin.getline(name, 50);

        cout << "Enter Phone: ";
        cin.getline(phone, 20);

        cout << "Enter Email: ";
        cin.getline(email, 50);
    }

    void displayPerson() const
    {
        cout << left
             << setw(8) << id
             << setw(25) << name
             << setw(18) << phone
             << setw(30) << email;
    }

    int getID() const
    {
        return id;
    }
};


// ---------------------------------------------------------
// STUDENT CLASS
// ---------------------------------------------------------
class Student : public Person
{
private:
    char branch[40];
    int semester;
    float marks;
    float attendance;
    float fees;

public:
    Student()
    {
        strcpy(branch, "");
        semester = 0;
        marks = 0;
        attendance = 0;
        fees = 0;
    }

    void input()
    {
        cout << "\n========== ADD STUDENT ==========\n";

        inputPerson();

        cout << "Enter Branch: ";
        cin.getline(branch, 40);

        cout << "Enter Semester: ";
        cin >> semester;

        cout << "Enter Marks: ";
        cin >> marks;

        cout << "Enter Attendance (%): ";
        cin >> attendance;

        cout << "Enter Fees Due: ";
        cin >> fees;
    }

    void display() const
    {
        displayPerson();

        cout << left
             << setw(15) << branch
             << setw(10) << semester
             << setw(10) << marks
             << setw(15) << attendance
             << setw(12) << fees
             << endl;
    }

    void update()
    {
        cin.ignore();

        cout << "\nEnter New Name: ";
        cin.getline(name, 50);

        cout << "Enter New Phone: ";
        cin.getline(phone, 20);

        cout << "Enter New Email: ";
        cin.getline(email, 50);

        cout << "Enter New Branch: ";
        cin.getline(branch, 40);

        cout << "Enter New Semester: ";
        cin >> semester;

        cout << "Enter New Marks: ";
        cin >> marks;

        cout << "Enter New Attendance: ";
        cin >> attendance;

        cout << "Enter New Fees Due: ";
        cin >> fees;
    }

    float getMarks() const
    {
        return marks;
    }

    float getAttendance() const
    {
        return attendance;
    }
};


// ---------------------------------------------------------
// FACULTY CLASS
// ---------------------------------------------------------
class Faculty : public Person
{
private:
    char department[40];
    char designation[40];
    float salary;

public:
    Faculty()
    {
        strcpy(department, "");
        strcpy(designation, "");
        salary = 0;
    }

    void input()
    {
        cout << "\n========== ADD FACULTY ==========\n";

        inputPerson();

        cout << "Enter Department: ";
        cin.getline(department, 40);

        cout << "Enter Designation: ";
        cin.getline(designation, 40);

        cout << "Enter Salary: ";
        cin >> salary;
    }

    void display() const
    {
        displayPerson();

        cout << left
             << setw(20) << department
             << setw(20) << designation
             << setw(12) << salary
             << endl;
    }

    void update()
    {
        cin.ignore();

        cout << "Enter New Name: ";
        cin.getline(name, 50);

        cout << "Enter New Phone: ";
        cin.getline(phone, 20);

        cout << "Enter New Email: ";
        cin.getline(email, 50);

        cout << "Enter New Department: ";
        cin.getline(department, 40);

        cout << "Enter New Designation: ";
        cin.getline(designation, 40);

        cout << "Enter New Salary: ";
        cin >> salary;
    }
};


// ---------------------------------------------------------
// COURSE CLASS
// ---------------------------------------------------------
class Course
{
private:
    int courseID;
    char courseName[50];
    char department[40];
    int credits;

public:
    Course()
    {
        courseID = 0;
        strcpy(courseName, "");
        strcpy(department, "");
        credits = 0;
    }

    void input()
    {
        cout << "\n========== ADD COURSE ==========\n";

        cout << "Enter Course ID: ";
        cin >> courseID;
        cin.ignore();

        cout << "Enter Course Name: ";
        cin.getline(courseName, 50);

        cout << "Enter Department: ";
        cin.getline(department, 40);

        cout << "Enter Credits: ";
        cin >> credits;
    }

    void display() const
    {
        cout << left
             << setw(12) << courseID
             << setw(30) << courseName
             << setw(20) << department
             << setw(10) << credits
             << endl;
    }

    int getID() const
    {
        return courseID;
    }

    void update()
    {
        cin.ignore();

        cout << "Enter New Course Name: ";
        cin.getline(courseName, 50);

        cout << "Enter New Department: ";
        cin.getline(department, 40);

        cout << "Enter New Credits: ";
        cin >> credits;
    }
};


// =========================================================
// STUDENT FILE FUNCTIONS
// =========================================================

void addStudent()
{
    Student s;
    s.input();

    ofstream file("students.dat", ios::binary | ios::app);

    if (!file)
    {
        cout << "Error opening student file!\n";
        return;
    }

    file.write((char*)&s, sizeof(s));
    file.close();

    cout << "\nStudent added successfully!\n";
}


void displayStudents()
{
    Student s;

    ifstream file("students.dat", ios::binary);

    if (!file)
    {
        cout << "\nNo student records found.\n";
        return;
    }

    cout << "\n================ STUDENT RECORDS ================\n";

    cout << left
         << setw(8) << "ID"
         << setw(25) << "Name"
         << setw(18) << "Phone"
         << setw(30) << "Email"
         << setw(15) << "Branch"
         << setw(10) << "Sem"
         << setw(10) << "Marks"
         << setw(15) << "Attendance"
         << setw(12) << "Fees"
         << endl;

    cout << string(163, '-') << endl;

    while (file.read((char*)&s, sizeof(s)))
    {
        s.display();
    }

    file.close();
}


void searchStudent()
{
    int searchID;
    bool found = false;

    cout << "\nEnter Student ID to search: ";
    cin >> searchID;

    Student s;

    ifstream file("students.dat", ios::binary);

    while (file.read((char*)&s, sizeof(s)))
    {
        if (s.getID() == searchID)
        {
            cout << "\nStudent Found!\n\n";
            s.display();
            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nStudent not found!\n";
}


void updateStudent()
{
    int searchID;
    bool found = false;

    cout << "\nEnter Student ID to update: ";
    cin >> searchID;

    fstream file("students.dat",
                 ios::binary | ios::in | ios::out);

    Student s;

    while (file.read((char*)&s, sizeof(s)))
    {
        if (s.getID() == searchID)
        {
            streampos position =
                file.tellg() - streamoff(sizeof(s));

            cout << "\nEnter updated information:\n";

            s.update();

            file.seekp(position);
            file.write((char*)&s, sizeof(s));

            found = true;
            cout << "\nStudent updated successfully!\n";
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nStudent not found!\n";
}


void deleteStudent()
{
    int searchID;
    bool found = false;

    cout << "\nEnter Student ID to delete: ";
    cin >> searchID;

    ifstream file("students.dat", ios::binary);
    ofstream temp("temp.dat", ios::binary);

    Student s;

    while (file.read((char*)&s, sizeof(s)))
    {
        if (s.getID() == searchID)
        {
            found = true;
        }
        else
        {
            temp.write((char*)&s, sizeof(s));
        }
    }

    file.close();
    temp.close();

    remove("students.dat");
    rename("temp.dat", "students.dat");

    if (found)
        cout << "\nStudent deleted successfully!\n";
    else
        cout << "\nStudent not found!\n";
}


// =========================================================
// FACULTY FILE FUNCTIONS
// =========================================================

void addFaculty()
{
    Faculty f;
    f.input();

    ofstream file("faculty.dat", ios::binary | ios::app);

    file.write((char*)&f, sizeof(f));

    file.close();

    cout << "\nFaculty added successfully!\n";
}


void displayFaculty()
{
    Faculty f;

    ifstream file("faculty.dat", ios::binary);

    if (!file)
    {
        cout << "\nNo faculty records found.\n";
        return;
    }

    cout << "\n================ FACULTY RECORDS ================\n";

    cout << left
         << setw(8) << "ID"
         << setw(25) << "Name"
         << setw(18) << "Phone"
         << setw(30) << "Email"
         << setw(20) << "Department"
         << setw(20) << "Designation"
         << setw(12) << "Salary"
         << endl;

    cout << string(133, '-') << endl;

    while (file.read((char*)&f, sizeof(f)))
    {
        f.display();
    }

    file.close();
}


void searchFaculty()
{
    int searchID;
    bool found = false;

    cout << "\nEnter Faculty ID: ";
    cin >> searchID;

    Faculty f;

    ifstream file("faculty.dat", ios::binary);

    while (file.read((char*)&f, sizeof(f)))
    {
        if (f.getID() == searchID)
        {
            cout << "\nFaculty Found!\n";
            f.display();

            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nFaculty not found!\n";
}


void updateFaculty()
{
    int searchID;
    bool found = false;

    cout << "\nEnter Faculty ID to update: ";
    cin >> searchID;

    fstream file("faculty.dat",
                 ios::binary | ios::in | ios::out);

    Faculty f;

    while (file.read((char*)&f, sizeof(f)))
    {
        if (f.getID() == searchID)
        {
            streampos position =
                file.tellg() - streamoff(sizeof(f));

            f.update();

            file.seekp(position);
            file.write((char*)&f, sizeof(f));

            found = true;

            cout << "\nFaculty updated successfully!\n";
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nFaculty not found!\n";
}


void deleteFaculty()
{
    int searchID;
    bool found = false;

    cout << "\nEnter Faculty ID to delete: ";
    cin >> searchID;

    ifstream file("faculty.dat", ios::binary);
    ofstream temp("temp.dat", ios::binary);

    Faculty f;

    while (file.read((char*)&f, sizeof(f)))
    {
        if (f.getID() == searchID)
        {
            found = true;
        }
        else
        {
            temp.write((char*)&f, sizeof(f));
        }
    }

    file.close();
    temp.close();

    remove("faculty.dat");
    rename("temp.dat", "faculty.dat");

    if (found)
        cout << "\nFaculty deleted successfully!\n";
    else
        cout << "\nFaculty not found!\n";
}


// =========================================================
// COURSE FILE FUNCTIONS
// =========================================================

void addCourse()
{
    Course c;
    c.input();

    ofstream file("courses.dat", ios::binary | ios::app);

    file.write((char*)&c, sizeof(c));

    file.close();

    cout << "\nCourse added successfully!\n";
}


void displayCourses()
{
    Course c;

    ifstream file("courses.dat", ios::binary);

    if (!file)
    {
        cout << "\nNo course records found.\n";
        return;
    }

    cout << "\n================ COURSE RECORDS ================\n";

    cout << left
         << setw(12) << "Course ID"
         << setw(30) << "Course Name"
         << setw(20) << "Department"
         << setw(10) << "Credits"
         << endl;

    cout << string(72, '-') << endl;

    while (file.read((char*)&c, sizeof(c)))
    {
        c.display();
    }

    file.close();
}


void searchCourse()
{
    int searchID;
    bool found = false;

    cout << "\nEnter Course ID: ";
    cin >> searchID;

    Course c;

    ifstream file("courses.dat", ios::binary);

    while (file.read((char*)&c, sizeof(c)))
    {
        if (c.getID() == searchID)
        {
            cout << "\nCourse Found!\n";
            c.display();

            found = true;
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nCourse not found!\n";
}


void updateCourse()
{
    int searchID;
    bool found = false;

    cout << "\nEnter Course ID to update: ";
    cin >> searchID;

    fstream file("courses.dat",
                 ios::binary | ios::in | ios::out);

    Course c;

    while (file.read((char*)&c, sizeof(c)))
    {
        if (c.getID() == searchID)
        {
            streampos position =
                file.tellg() - streamoff(sizeof(c));

            c.update();

            file.seekp(position);
            file.write((char*)&c, sizeof(c));

            found = true;

            cout << "\nCourse updated successfully!\n";
            break;
        }
    }

    file.close();

    if (!found)
        cout << "\nCourse not found!\n";
}


void deleteCourse()
{
    int searchID;
    bool found = false;

    cout << "\nEnter Course ID to delete: ";
    cin >> searchID;

    ifstream file("courses.dat", ios::binary);
    ofstream temp("temp.dat", ios::binary);

    Course c;

    while (file.read((char*)&c, sizeof(c)))
    {
        if (c.getID() == searchID)
        {
            found = true;
        }
        else
        {
            temp.write((char*)&c, sizeof(c));
        }
    }

    file.close();
    temp.close();

    remove("courses.dat");
    rename("temp.dat", "courses.dat");

    if (found)
        cout << "\nCourse deleted successfully!\n";
    else
        cout << "\nCourse not found!\n";
}


// =========================================================
// STUDENT MENU
// =========================================================

void studentMenu()
{
    int choice;

    do
    {
        cout << "\n\n";
        cout << "========================================\n";
        cout << "          STUDENT MANAGEMENT\n";
        cout << "========================================\n";

        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "0. Back to Main Menu\n";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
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
            updateStudent();
            break;

        case 5:
            deleteStudent();
            break;

        case 0:
            break;

        default:
            cout << "\nInvalid choice!\n";
        }

    } while (choice != 0);
}


// =========================================================
// FACULTY MENU
// =========================================================

void facultyMenu()
{
    int choice;

    do
    {
        cout << "\n\n";
        cout << "========================================\n";
        cout << "          FACULTY MANAGEMENT\n";
        cout << "========================================\n";

        cout << "1. Add Faculty\n";
        cout << "2. Display Faculty\n";
        cout << "3. Search Faculty\n";
        cout << "4. Update Faculty\n";
        cout << "5. Delete Faculty\n";
        cout << "0. Back to Main Menu\n";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addFaculty();
            break;

        case 2:
            displayFaculty();
            break;

        case 3:
            searchFaculty();
            break;

        case 4:
            updateFaculty();
            break;

        case 5:
            deleteFaculty();
            break;

        case 0:
            break;

        default:
            cout << "\nInvalid choice!\n";
        }

    } while (choice != 0);
}


// =========================================================
// COURSE MENU
// =========================================================

void courseMenu()
{
    int choice;

    do
    {
        cout << "\n\n";
        cout << "========================================\n";
        cout << "           COURSE MANAGEMENT\n";
        cout << "========================================\n";

        cout << "1. Add Course\n";
        cout << "2. Display Courses\n";
        cout << "3. Search Course\n";
        cout << "4. Update Course\n";
        cout << "5. Delete Course\n";
        cout << "0. Back to Main Menu\n";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            addCourse();
            break;

        case 2:
            displayCourses();
            break;

        case 3:
            searchCourse();
            break;

        case 4:
            updateCourse();
            break;

        case 5:
            deleteCourse();
            break;

        case 0:
            break;

        default:
            cout << "\nInvalid choice!\n";
        }

    } while (choice != 0);
}


// =========================================================
// LOGIN
// =========================================================

bool login()
{
    string username;
    string password;

    cout << "\n========================================\n";
    cout << "        COLLEGE MANAGEMENT SYSTEM\n";
    cout << "========================================\n";

    cout << "\nUsername: ";
    cin >> username;

    cout << "Password: ";
    cin >> password;

    if (username == "admin" && password == "admin123")
    {
        cout << "\nLogin successful!\n";
        return true;
    }

    cout << "\nInvalid username or password!\n";
    return false;
}


// =========================================================
// MAIN MENU
// =========================================================

void mainMenu()
{
    int choice;

    do
    {
        cout << "\n\n";
        cout << "============================================\n";
        cout << "          COLLEGE MANAGEMENT SYSTEM\n";
        cout << "============================================\n";

        cout << "1. Student Management\n";
        cout << "2. Faculty Management\n";
        cout << "3. Course Management\n";
        cout << "4. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            studentMenu();
            break;

        case 2:
            facultyMenu();
            break;

        case 3:
            courseMenu();
            break;

        case 4:
            cout << "\nThank you for using CMS!\n";
            break;

        default:
            cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 4);
}


// =========================================================
// MAIN FUNCTION
// =========================================================

int main()
{
    if (login())
    {
        mainMenu();
    }

    return 0;
}