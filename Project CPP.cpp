#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

struct Course
{
    string name;
    string code;
    int creditHours;
};

struct StudentCourse
{
    string courseCode;
    float degree;
};

struct Student
{
    string name;
    int id;
    int level;
    string group;
    float gpa;
    StudentCourse courses[5];
    int courseCount = 0;
};

const int MaxStudents = 120;
const int MaxCourses = 12;
const int MaxCoursesForStudent = 5;

Student students[MaxStudents];
Course courses[MaxCourses];
int studentCount = 0;
int courseCount = 0;

void showMenu()
{
    cout << endl;
    cout << "+***************************************************************+" << endl;
    cout << "|                   Faculty Management System                   |" << endl;
    cout << "+***************************************************************+" << endl;
    cout << "| 1. Add Student                                                |" << endl;
    cout << "| 2. Update Student                                             |" << endl;
    cout << "| 3. Delete Student                                             |" << endl;
    cout << "| 4. Add Course                                                 |" << endl;
    cout << "| 5. Update Course                                              |" << endl;
    cout << "| 6. Delete Course                                              |" << endl;
    cout << "| 7. Assign Course and Degree to Student                        |" << endl;
    cout << "| 8. Display All Students                                       |" << endl;
    cout << "| 9. Display Student with Max Degree in Each Course             |" << endl;
    cout << "|10. Display Students by Level                                  |" << endl;
    cout << "|11. Search Student by ID or Name                               |" << endl;
    cout << "|12. Search Course by Name or Code                              |" << endl;
    cout << "| 0. Exit                                                       |" << endl;
    cout << "+===============================================================+" << endl;
    cout << "Enter your choice: ";
}

void addStudent()
{
    if (studentCount >= MaxStudents)
    {
        cout << endl;
        cout << "==============================" << endl;
        cout << "    Limit has been reached.   " << endl;
        cout << "==============================" << endl;
        return;
    }
    Student x;
    while (true)
    {
        cout << "Enter student ID: ";
        if (!(cin >> x.id))
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << endl;
            cout << "===============================================" << endl;
            cout << "        Invalid input. ID must be a number.     " << endl;
            cout << "===============================================" << endl;
            continue;
        }
        bool exists = false;
        for (int i = 0; i < studentCount; i++)
        {
            if (students[i].id == x.id)
            {
                exists = true;
                break;
            }
        }
        if (exists)
        {
            cout << endl;
            cout << "===================================================================" << endl;
            cout << "       This ID already exists. Please enter a different one.       " << endl;
            cout << "===================================================================" << endl;
            continue;
        }
        cin.ignore(1000, '\n');
        break;
    }
    cout << "Enter student name: ";
    getline(cin, x.name);
    while (true)
    {
        cout << "Enter level (1 to 4): ";
        if (!(cin >> x.level) || x.level < 1 || x.level > 4)
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << endl;
            cout << "=============================================================" << endl;
            cout << "         Invalid input. Level must be between 1 and 4.        " << endl;
            cout << "=============================================================" << endl;
        }
        else
        {
            cin.ignore(1000, '\n');
            break;
        }
    }
    cout << "Enter group: ";
    getline(cin, x.group);
    while (true)
    {
        cout << "Enter GPA (0.0 to 4.0): ";
        if (!(cin >> x.gpa) || x.gpa < 0.0 || x.gpa > 4.0)
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << endl;
            cout << "=======================================================================" << endl;
            cout << "       Invalid input. GPA must be a number between 0.0 and 4.0.        " << endl;
            cout << "=======================================================================" << endl;
        }
        else
        {
            cin.ignore(1000, '\n');
            break;
        }
    }

    students[studentCount++] = x;
    cout << endl;
    cout << "=======================================" << endl;
    cout << "        Student added successfully.     " << endl;
    cout << "=======================================" << endl;
}

void updateStudent()
{
    int searchID;
    bool found = false;
    cout << "Enter the student ID to update: ";
    cin >> searchID;
    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].id == searchID)
        {
            found = true;
            int choice;
            while (true)
            {
                cout << "\n+==========================================+\n";
                cout << "|            Student Update Options        |\n";
                cout << "+============================================+\n";
                cout << "| 1. Update ID                               |\n";
                cout << "| 2. Update Name                             |\n";
                cout << "| 3. Update Level                            |\n";
                cout << "| 4. Update Group                            |\n";
                cout << "| 5. Update GPA                              |\n";
                cout << "| 6. Update All Fields                       |\n";
                cout << "+============================================+\n";
                cout << "Enter your choice (1-6): ";
                cin >> choice;
                if (choice < 1 || choice > 6)
                {
                    cout << endl;
                    cout << "==================================================================" << endl;
                    cout << "       Invalid choice. Please choose a number between 1 and 6.    " << endl;
                    cout << "==================================================================" << endl;
                    continue;
                }
                if (choice == 1 || choice == 6)
                {
                    int newID;
                    while (true)
                    {
                        cout << "Enter new student ID: ";
                        cin >> newID;
                        bool idExists = false;
                        for (int j = 0; j < studentCount; j++)
                        {
                            if (j != i && students[j].id == newID)
                            {
                                idExists = true;
                                break;
                            }
                        }
                        if (idExists)
                        {
                            cout << endl;
                            cout << "=======================================================================================================" << endl;
                            cout << "               This ID is already used by another student. Please enter a different ID.                " << endl;
                            cout << "=======================================================================================================" << endl;
                        }
                        else
                        {
                            students[i].id = newID;
                            break;
                        }
                    }
                }
                if (choice == 2 || choice == 6)
                {
                    cin.ignore();
                    cout << "Enter new name: ";
                    getline(cin, students[i].name);
                }
                if (choice == 3 || choice == 6)
                {
                    while (true)
                    {
                        cout << "Enter new level (1 to 4): ";
                        cin >> students[i].level;
                        if (students[i].level >= 1 && students[i].level <= 4)
                            break;
                        else
                            cout << endl;
                        cout << "=======================================" << endl;
                        cout << "       Invalid level. Try again.       " << endl;
                        cout << "=======================================" << endl;
                    }
                }
                if (choice == 4 || choice == 6)
                {
                    cout << "Enter new group: ";
                    cin >> students[i].group;
                }
                if (choice == 5 || choice == 6)
                {
                    while (true)
                    {
                        cout << "Enter new GPA (0.0 to 4.0): ";
                        cin >> students[i].gpa;
                        if (students[i].gpa >= 0.0 && students[i].gpa <= 4.0)
                            break;
                        else
                            cout << endl;
                        cout << "===================================" << endl;
                        cout << "       Invalid GPA. Try again.     " << endl;
                        cout << "===================================" << endl;
                    }
                }
                cout << endl;
                cout << "===========================================" << endl;
                cout << "       Student updated successfully.       " << endl;
                cout << "===========================================" << endl;
                break;
            }
            break;
        }
    }
    if (!found)
    {
        cout << "Student with ID " << searchID << " not found." << endl;
    }
}

void deleteStudent()
{
    int deleteID;
    bool found = false;
    cout << "Enter the student ID to delete: ";
    cin >> deleteID;
    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].id == deleteID)
        {
            found = true;
            for (int j = i; j < studentCount - 1; j++)
            {
                students[j] = students[j + 1];
            }
            studentCount--;
            cout << endl;
            cout << "==========================================" << endl;
            cout << "       Student deleted successfully.      " << endl;
            cout << "==========================================" << endl;
            break;
        }
    }
    if (!found)
    {
        cout << endl;
        cout << "===========================================================" << endl;
        cout << "       Student with ID " << deleteID << " not found.       " << endl;
        cout << "===========================================================" << endl;
    }
}

void addCourse()
{
    if (courseCount >= MaxCourses)
    {
        cout << endl;
        cout << "=======================================" << endl;
        cout << "       Course limit has been reached.  " << endl;
        cout << "=======================================" << endl;
        return;
    }
    Course a;
    cin.ignore();
    cout << "Enter course name: ";
    getline(cin, a.name);
    cout << "Enter course code: ";
    getline(cin, a.code);
    while (true)
    {
        cout << "Enter credit hours: ";
        if (!(cin >> a.creditHours) || a.creditHours <= 0)
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter a positive integer." << endl;
        }
        else
        {
            cin.ignore(1000, '\n');
            break;
        }
    }
    courses[courseCount++] = a;
    cout << "\n";
    cout << "======================================\n";
    cout << "       Course added successfully.     \n";
    cout << "======================================\n";
}

void updateCourse()
{
    string searchCode;
    bool found = false;
    cout << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "|         Update Course Information           |" << endl;
    cout << "+---------------------------------------------+" << endl;
    cout << "Enter the course code to update: ";
    cin.ignore();
    getline(cin, searchCode);
    for (int i = 0; i < courseCount; i++)
    {
        if (courses[i].code == searchCode)
        {
            found = true;
            cout << endl;
            cout << "+=============================+" << endl;
            cout << "|   Course found!             |" << endl;
            cout << "|   Enter new information:    |" << endl;
            cout << "+=============================+" << endl;
            cout << "Enter new course name: ";
            getline(cin, courses[i].name);
            cout << "Enter new course code: ";
            getline(cin, courses[i].code);
            while (true)
            {
                cout << "Enter new credit hours: ";
                if (!(cin >> courses[i].creditHours) || courses[i].creditHours <= 0)
                {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << "Invalid input. Please enter a positive integer." << endl;
                }
                else
                {
                    cin.ignore(1000, '\n');
                    break;
                }
            }
            cout << endl;
            cout << "+===================================+" << endl;
            cout << "|   Course updated successfully!    |" << endl;
            cout << "+===================================+" << endl;
            break;
        }
    }
    if (!found)
    {
        cout << "+----------------------------------------------+" << endl;
        cout << "|  Course with code \"" << searchCode << "\" not found.  |" << endl;
        cout << "+----------------------------------------------+" << endl;
    }
}

void deleteCourse()
{
    string deleteCode;
    bool found = false;
    cout << "+------------------------------------------+" << endl;
    cout << "|      Enter the course code to delete     |" << endl;
    cout << "+------------------------------------------+" << endl;
    cout << "Course code: ";
    cin >> deleteCode;
    for (int i = 0; i < courseCount; i++)
    {
        if (courses[i].code == deleteCode)
        {
            found = true;
            for (int j = i; j < courseCount - 1; j++)
            {
                courses[j] = courses[j + 1];
            }
            courseCount--;
            cout << "\n+------------------------------------+\n";
            cout << "|      Course deleted successfully.     |\n";
            cout << "+--------------------------------------+\n";
            break;
        }
    }
    if (!found)
    {
        cout << "\n+-----------------------------------------------------+\n";
        cout << "|   Course with code \"" << deleteCode << "\" not found.   |\n";
        cout << "+-----------------------------------------------------+\n";
    }
}

void assignCourseToStudent()
{
    int studentID;
    string courseCode;
    float degree;
    bool studentFound = false;
    bool courseFound = false;
    cout << "\n+--------------------------------+\n";
    cout << "|      Enter student ID          |\n";
    cout << "+--------------------------------+\n";
    cout << "Student ID: ";
    cin >> studentID;
    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].id == studentID)
        {
            studentFound = true;
            cout << "\n+----------------------------------------+\n";
            cout << "|      Enter course code to assign       |\n";
            cout << "+----------------------------------------+\n";
            cout << "Course code: ";
            cin >> courseCode;
            for (int j = 0; j < courseCount; j++)
            {
                if (courses[j].code == courseCode)
                {
                    courseFound = true;
                    break;
                }
            }
            if (!courseFound)
            {
                cout << endl;
                cout << "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx" << endl;
                cout << "           Course not found. Please add the course first.         " << endl;
                cout << "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx" << endl;
                return;
            }
            bool alreadyAssigned = false;
            for (int k = 0; k < students[i].courseCount; k++)
            {
                if (students[i].courses[k].courseCode == courseCode)
                {
                    alreadyAssigned = true;
                    char choice;
                    cout << "+-------------------------------------------------------------+" << endl;
                    cout << "|  This course is already assigned to the student.            |" << endl;
                    cout << "|  Do you want to update the degree? (y/n):                    |" << endl;
                    cout << "+-------------------------------------------------------------+" << endl;
                    cout << "Your choice: ";
                    cin >> choice;
                    if (choice == 'y' || choice == 'Y')
                    {
                        while (true)
                        {
                            cout << "+----------------------------------------------------------+" << endl;
                            cout << "|  Enter new degree for this course (0 - 100)              |" << endl;
                            cout << "+----------------------------------------------------------+" << endl;
                            cout << "New Degree: ";
                            cin >> degree;
                            if (cin.fail())
                            {
                                cin.clear();
                                cin.ignore(100, '\n');
                                cout << "+------------------------------------------------------------+" << endl;
                                cout << "|  Invalid input. Please enter a numeric value.              |" << endl;
                                cout << "+------------------------------------------------------------+" << endl;
                                continue;
                            }
                            if (degree >= 0 && degree <= 100)
                            {
                                students[i].courses[k].degree = degree;
                                cout << "+==========================================+" << endl;
                                cout << "|      Degree updated successfully.         |" << endl;
                                cout << "+==========================================+" << endl;
                                return;
                            }
                            else
                            {
                                cout << "+--------------------------------------------------+" << endl;
                                cout << "|  Invalid degree. Must be between 0 and 100.      |" << endl;
                                cout << "+--------------------------------------------------+" << endl;
                            }
                        }
                    }
                    else
                    {
                        cout << "+======================================+" << endl;
                        cout << "|      Course assignment skipped.       |" << endl;
                        cout << "+======================================+" << endl;
                        return;
                    }
                }
            }
            if (!alreadyAssigned)
            {
                if (students[i].courseCount >= MaxCoursesForStudent)
                {
                    cout << "+--------------------------------------------------------------+" << endl;
                    cout << "|  This student already has the maximum number of courses.     |" << endl;
                    cout << "+--------------------------------------------------------------+" << endl;
                    return;
                }
                while (true)
                {
                    cout << "+--------------------------------------------------+" << endl;
                    cout << "|  Enter degree for this course (0 - 100):         |" << endl;
                    cout << "+--------------------------------------------------+" << endl;
                    cout << "Degree: ";
                    cin >> degree;
                    if (cin.fail())
                    {
                        cin.clear();
                        cin.ignore(100, '\n');
                        cout << "+--------------------------------------------------------------+" << endl;
                        cout << "|  Invalid input. Please enter a numeric value.                |" << endl;
                        cout << "+--------------------------------------------------------------+" << endl;
                        continue;
                    }
                    if (degree >= 0 && degree <= 100)
                    {
                        break;
                    }
                    else
                    {
                        cout << "+--------------------------------------------------------------+" << endl;
                        cout << "|  Invalid degree. Must be between 0 and 100.                  |" << endl;
                        cout << "+--------------------------------------------------------------+" << endl;
                    }
                }
                students[i].courses[students[i].courseCount].courseCode = courseCode;
                students[i].courses[students[i].courseCount].degree = degree;
                students[i].courseCount++;
                cout << "+=============================================================+" << endl;
                cout << "|  Course assigned to student successfully.                    |" << endl;
                cout << "+=============================================================+" << endl;
                return;
            }
        }
    }
    if (!studentFound)
    {
        cout << "+----------------------------+" << endl;
        cout << "|      Student not found.    |" << endl;
        cout << "+----------------------------+" << endl;
    }
}

void displayAllStudents()
{
    if (studentCount == 0)
    {
        cout << "+-----------------------------+" << endl;
        cout << "|      No students available.  |" << endl;
        cout << "+-----------------------------+" << endl;
        return;
    }
    for (int i = 0; i < studentCount; i++)
    {
        cout << "\n--- Student " << (i + 1) << " ---" << endl;
        cout << "Name: " << students[i].name << endl;
        cout << "ID: " << students[i].id << endl;
        cout << "Level: " << students[i].level << endl;
        cout << "Group: " << students[i].group << endl;
        cout << "GPA: " << students[i].gpa << endl;
        if (students[i].courseCount == 0)
        {
            cout << "No courses assigned." << endl;
        }
        else
        {
            cout << "Courses: " << endl;
            for (int j = 0; j < students[i].courseCount; j++)
            {
                cout << "  Course code: " << students[i].courses[j].courseCode
                     << " (Degree: " << students[i].courses[j].degree << ")" << endl;
            }
        }
    }
    cout << endl;
    cout << "+=====================================+" << endl;
    cout << "  Total number of students: " << setw(4) << studentCount << endl;
    cout << "+=====================================+" << endl;
}

void displayStudentWithMaxDegreeInEachCourse()
{
    if (courseCount == 0)
    {
        cout << "+-----------------------------+" << endl;
        cout << "|   No courses available.     |" << endl;
        cout << "+-----------------------------+" << endl;
        return;
    }
    for (int i = 0; i < courseCount; i++)
    {
        string courseCode = courses[i].code;
        string courseName = courses[i].name;
        float maxDegree = -1;
        for (int j = 0; j < studentCount; j++)
        {
            for (int k = 0; k < students[j].courseCount; k++)
            {
                if (students[j].courses[k].courseCode == courseCode)
                {
                    if (students[j].courses[k].degree > maxDegree)
                    {
                        maxDegree = students[j].courses[k].degree;
                    }
                }
            }
        }
        cout << endl;
        cout << "+=============================================+" << endl;
        cout << " Course: " << setw(40) << left << courseName
             << " (" << courseCode << ") " << endl;
        cout << "+=============================================+" << endl;
        if (maxDegree == -1)
        {
            cout << "+------------------------------------------------+" << endl;
            cout << "|   No student has taken this course.            |" << endl;
            cout << "+------------------------------------------------+" << endl;
            continue;
        }
        Student topStudents[MaxStudents];
        int count = 0;
        for (int j = 0; j < studentCount; j++)
        {
            for (int k = 0; k < students[j].courseCount; k++)
            {
                if (students[j].courses[k].courseCode == courseCode &&
                    students[j].courses[k].degree == maxDegree)
                {
                    topStudents[count++] = students[j];
                    break;
                }
            }
        }
        for (int x = 0; x < count - 1; x++)
        {
            for (int y = x + 1; y < count; y++)
            {
                if (topStudents[x].id > topStudents[y].id)
                {
                    swap(topStudents[x], topStudents[y]);
                }
            }
        }
        cout << "+------------------------------------------------+" << endl;
        cout << " Top student(s) with degree: " << maxDegree << endl;
        cout << "+------------------------------------------------+" << endl;
        for (int z = 0; z < count; z++)
        {
            cout << " - " << topStudents[z].name
                 << " (ID: " << topStudents[z].id << ")" << endl;
        }
        cout << "+------------------------------------------------+" << endl;
    }
}

void displayStudentsByLevel()
{
    int level;
    cout << "+-------------------------------------+" << endl;
    cout << "|      Enter level (1 to 4):           |" << endl;
    cout << "+-------------------------------------+" << endl;
    cout << "Level: ";
    cin >> level;
    Student levelStudents[MaxStudents];
    int count = 0;
    for (int i = 0; i < studentCount; i++)
    {
        if (students[i].level == level)
        {
            levelStudents[count++] = students[i];
        }
    }
    if (count == 0)
    {
        cout << "+-------------------------------------------+" << endl;
        cout << "  No students found in level " << level << "." << endl;
        cout << "+-------------------------------------------+" << endl;
        return;
    }
    for (int i = 0; i < count - 1; i++)
    {
        for (int j = i + 1; j < count; j++)
        {
            if (levelStudents[i].id > levelStudents[j].id)
            {
                swap(levelStudents[i], levelStudents[j]);
            }
        }
    }
    cout << endl;
    cout << "+======================================+" << endl;
    cout << "  Students in level " << level << ":" << endl;
    cout << "+======================================+" << endl;
    for (int i = 0; i < count; i++)
    {
        cout << "Name : " << levelStudents[i].name << endl;
        cout << "ID   : " << levelStudents[i].id << endl;
        cout << "Group: " << levelStudents[i].group << endl;
        cout << "GPA  : " << levelStudents[i].gpa << endl;
        cout << "+--------------------------------------+" << endl;
    }
}

void searchStudent()
{
    string input;
    cout << "+-----------------------------------------------+" << endl;
    cout << "| Enter student ID or name to search:           |" << endl;
    cout << "+-----------------------------------------------+" << endl;
    cout << "Search: ";
    cin >> input;
    bool found = false;
    for (int i = 0; i < studentCount; i++)
    {
        if (to_string(students[i].id) == input || students[i].name == input)
        {
            cout << endl;
            cout << "+========================+" << endl;
            cout << "|      Student Found     |" << endl;
            cout << "+========================+" << endl;
            cout << "Name : " << students[i].name << endl;
            cout << "ID   : " << students[i].id << endl;
            cout << "Level: " << students[i].level << endl;
            cout << "Group: " << students[i].group << endl;
            cout << "GPA  : " << students[i].gpa << endl;
            cout << "+========================+" << endl;
            found = true;
            break;
        }
    }
    if (!found)
    {
        cout << endl;
        cout << "+----------------------------+" << endl;
        cout << "|      Student not found.     |" << endl;
        cout << "+----------------------------+" << endl;
    }
}

void searchCourse()
{
    string input;
    cout << "+------------------------------------------------+" << endl;
    cout << "| Enter course name or code to search:           |" << endl;
    cout << "+------------------------------------------------+" << endl;
    cout << "Search: ";
    cin >> input;
    bool found = false;
    for (int i = 0; i < courseCount; i++)
    {
        if (courses[i].name == input || courses[i].code == input)
        {
            cout << endl;
            cout << "+=======================+" << endl;
            cout << "|      Course Found     |" << endl;
            cout << "+=======================+" << endl;
            cout << "Name         : " << courses[i].name << endl;
            cout << "Code         : " << courses[i].code << endl;
            cout << "Credit Hours : " << courses[i].creditHours << endl;
            cout << "+=======================+" << endl;
            found = true;
            break;
        }
    }
    if (!found)
    {
        cout << endl;
        cout << "+--------------------------+" << endl;
        cout << "|      Course not found.    |";
        cout << "+--------------------------+" << endl;
    }
}

int main()
{
    int choice;
    do
    {
        showMenu();
        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter a valid number." << endl;
            choice = -1;
            continue;
        }
        if (choice < 0 || choice > 12)
        {
            cout << "Invalid input. Please enter a number between 0 and 12." << endl;
            continue;
        }
        switch (choice)
        {
        case 1:
            addStudent();
            break;
        case 2:
            updateStudent();
            break;
        case 3:
            deleteStudent();
            break;
        case 4:
            addCourse();
            break;
        case 5:
            updateCourse();
            break;
        case 6:
            deleteCourse();
            break;
        case 7:
            assignCourseToStudent();
            break;
        case 8:
            displayAllStudents();
            break;
        case 9:
            displayStudentWithMaxDegreeInEachCourse();
            break;
        case 10:
            displayStudentsByLevel();
            break;
        case 11:
            searchStudent();
            break;
        case 12:
            searchCourse();
            break;
        case 0:
            cout << "Goodbye Eng.Amr\n";
            break;
        }
        cout << endl;
    } while (choice != 0);
    return 0;
}