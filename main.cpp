#include <iostream>
#include <fstream>
#include <string>

using namespace std;

// ---------------- Student Class ----------------
class Student {

private:
    int rollNo;
    string name;
    int marks;

public:

    // Add Student
    void addStudent() {

        ofstream file("students.txt", ios::app);

        cout << "Enter Roll Number: ";
        cin >> rollNo;

        cin.ignore();

        cout << "Enter Student Name: ";
        getline(cin, name);

        cout << "Enter Marks: ";
        cin >> marks;

        file << rollNo << endl;
        file << name << endl;
        file << marks << endl;

        file.close();

        cout << "Student Record Added Successfully!\n";
    }

    // Display Students
    void displayStudents() {

        ifstream file("students.txt");

        int rno, mks;
        string sname;

        cout << "\n----- Student Records -----\n";

        while (file >> rno) {

            file.ignore();
            getline(file, sname);
            file >> mks;

            cout << "Roll Number : " << rno << endl;
            cout << "Name        : " << sname << endl;
            cout << "Marks       : " << mks << endl;

            cout << "---------------------------\n";
        }

        file.close();
    }

    // Search Student
    void searchStudent() {

        int searchRoll;
        bool found = false;

        cout << "Enter Roll Number to Search: ";
        cin >> searchRoll;

        ifstream file("students.txt");

        int rno, mks;
        string sname;

        while (file >> rno) {

            file.ignore();
            getline(file, sname);
            file >> mks;

            if (rno == searchRoll) {

                cout << "\nStudent Found!\n";

                cout << "Roll Number : " << rno << endl;
                cout << "Name        : " << sname << endl;
                cout << "Marks       : " << mks << endl;

                found = true;
                break;
            }
        }

        file.close();

        if (!found)
            cout << "Student Record Not Found!\n";
    }

    // Update Student
    void updateStudent() {

        int updateRoll;
        bool found = false;

        cout << "Enter Roll Number to Update: ";
        cin >> updateRoll;

        ifstream infile("students.txt");
        ofstream outfile("temp.txt");

        int rno, mks;
        string sname;

        while (infile >> rno) {

            infile.ignore();
            getline(infile, sname);
            infile >> mks;

            if (rno == updateRoll) {

                found = true;

                cout << "Enter New Name: ";
                cin.ignore();
                getline(cin, sname);

                cout << "Enter New Marks: ";
                cin >> mks;

                cout << "Record Updated Successfully!\n";
            }

            outfile << rno << endl;
            outfile << sname << endl;
            outfile << mks << endl;
        }

        infile.close();
        outfile.close();

        remove("students.txt");
        rename("temp.txt", "students.txt");

        if (!found)
            cout << "Student Record Not Found!\n";
    }

    // Delete Student
    void deleteStudent() {

        int deleteRoll;
        bool found = false;

        cout << "Enter Roll Number to Delete: ";
        cin >> deleteRoll;

        ifstream infile("students.txt");
        ofstream outfile("temp.txt");

        int rno, mks;
        string sname;

        while (infile >> rno) {

            infile.ignore();
            getline(infile, sname);
            infile >> mks;

            if (rno == deleteRoll) {

                found = true;

                cout << "Record Deleted Successfully!\n";

                continue;
            }

            outfile << rno << endl;
            outfile << sname << endl;
            outfile << mks << endl;
        }

        infile.close();
        outfile.close();

        remove("students.txt");
        rename("temp.txt", "students.txt");

        if (!found)
            cout << "Student Record Not Found!\n";
    }
};

// ---------------- Main Function ----------------
int main() {

    Student s;

    int choice;

    do {

        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";

        cout << "1. Add Student\n";
        cout << "2. Display Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";

        cout << "Enter Your Choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            s.addStudent();
            break;

        case 2:
            s.displayStudents();
            break;

        case 3:
            s.searchStudent();
            break;

        case 4:
            s.updateStudent();
            break;

        case 5:
            s.deleteStudent();
            break;

        case 6:
            cout << "Exiting Program...\n";
            break;

        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}
