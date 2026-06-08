#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct Student
{
    int id;
    char name[50];
    int age;
    char course[50];
};

void addStudent()
{
    Student s;

    ofstream file("students.dat", ios::binary | ios::app);

    cout << "\nEnter Student ID: ";
    cin >> s.id;

    cin.ignore();

    cout << "Enter Name: ";
    cin.getline(s.name, 50);

    cout << "Enter Age: ";
    cin >> s.age;

    cin.ignore();

    cout << "Enter Course: ";
    cin.getline(s.course, 50);

    file.write((char*)&s, sizeof(s));
    file.close();

    cout << "\nStudent Added Successfully!\n";
}

void displayStudents()
{
    Student s;

    ifstream file("students.dat", ios::binary);

    cout << "\n---------------------------------------------\n";
    cout << "ID\tName\t\tAge\tCourse\n";
    cout << "---------------------------------------------\n";

    while(file.read((char*)&s, sizeof(s)))
    {
        cout << s.id << "\t"
             << s.name << "\t\t"
             << s.age << "\t"
             << s.course << endl;
    }

    file.close();
}

void searchStudent()
{
    int sid;
    Student s;
    bool found = false;

    cout << "\nEnter Student ID to Search: ";
    cin >> sid;

    ifstream file("students.dat", ios::binary);

    while(file.read((char*)&s, sizeof(s)))
    {
        if(s.id == sid)
        {
            cout << "\nStudent Found\n";
            cout << "ID: " << s.id << endl;
            cout << "Name: " << s.name << endl;
            cout << "Age: " << s.age << endl;
            cout << "Course: " << s.course << endl;

            found = true;
            break;
        }
    }

    file.close();

    if(!found)
        cout << "\nStudent Not Found!\n";
}

void deleteStudent()
{
    int sid;
    Student s;
    bool found = false;

    cout << "\nEnter Student ID to Delete: ";
    cin >> sid;

    ifstream file("students.dat", ios::binary);
    ofstream temp("temp.dat", ios::binary);

    while(file.read((char*)&s, sizeof(s)))
    {
        if(s.id == sid)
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

    if(found)
        cout << "\nRecord Deleted Successfully!\n";
    else
        cout << "\nStudent Not Found!\n";
}

void updateStudent()
{
    int sid;
    Student s;
    bool found = false;

    cout << "\nEnter Student ID to Update: ";
    cin >> sid;

    fstream file("students.dat", ios::binary | ios::in | ios::out);

    while(file.read((char*)&s, sizeof(s)))
    {
        if(s.id == sid)
        {
            cout << "\nEnter New Name: ";
            cin.ignore();
            cin.getline(s.name, 50);

            cout << "Enter New Age: ";
            cin >> s.age;

            cin.ignore();

            cout << "Enter New Course: ";
            cin.getline(s.course, 50);

            file.seekp(-sizeof(s), ios::cur);
            file.write((char*)&s, sizeof(s));

            found = true;
            break;
        }
    }

    file.close();

    if(found)
        cout << "\nRecord Updated Successfully!\n";
    else
        cout << "\nStudent Not Found!\n";
}

int main()
{
    int choice;

    do
    {
        cout << "\n====================================";
        cout << "\n STUDENT MANAGEMENT SYSTEM";
        cout << "\n====================================";
        cout << "\n1. Add Student";
        cout << "\n2. Display Students";
        cout << "\n3. Search Student";
        cout << "\n4. Update Student";
        cout << "\n5. Delete Student";
        cout << "\n6. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        switch(choice)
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

            case 6:
                cout << "\nThank You!\n";
                break;

            default:
                cout << "\nInvalid Choice!\n";
        }

    } while(choice != 6);

    return 0;
}
