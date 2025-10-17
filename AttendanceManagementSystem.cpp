#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <iomanip>
#include <cstdlib> // For system("cls")
#include <conio.h>

using namespace std;


struct Student {
    string name;
    string rollNumber;
};


class AttendanceManagementSystem {
    unordered_map<string, vector<Student>> batches;

public:

    void createBatch() {
        system("cls");
        string batchName;
        cout << "Enter Batch Name: ";
        cin.ignore();
        getline(cin, batchName);
        if (batches.find(batchName) != batches.end()) {
            cout << "Batch already exists!\n";
            return;
        }
        batches[batchName] = {};
        cout << "Batch " << batchName << " created successfully.\n";
    }

  
    void listBatches() {
        
        system("cls");
        if (batches.empty()) {
            cout << "No batches found.\n";
            return;
        }
        cout << "Existing Batches:\n";
        for (const auto &batch : batches) {
            cout << "- " << batch.first << endl;
        }
        
    }


    void deleteBatch() {
        system("cls");
        string batchName;
        cout << "Enter Batch Name to Delete: ";
        cin.ignore();
        getline(cin, batchName);
        if (batches.erase(batchName)) {
            cout << "Batch " << batchName << " deleted successfully.\n";
        } else {
            cout << "Batch not found.\n";
        }
    }

 
    void addStudent() {
        system("cls");
        string batchName, name, rollNumber;
        cout << "Enter Batch Name: ";
        cin.ignore();
        getline(cin, batchName);
        if (batches.find(batchName) == batches.end()) {
            cout << "Batch not found.\n";
            return;
        }
        cout << "Enter Student Name: ";
        getline(cin, name);
        cout << "Enter Roll Number: ";
        getline(cin, rollNumber);
        batches[batchName].push_back({name, rollNumber});
        cout << "Student added successfully to batch " << batchName << ".\n";
    }


    void viewStudents() {
        system("cls");
        string batchName;
        cout << "Enter Batch Name: ";
        cin.ignore();
        getline(cin, batchName);
        if (batches.find(batchName) == batches.end()) {
            cout << "Batch not found.\n";
            return;
        }
        const auto &students = batches[batchName];
        if (students.empty()) {
            cout << "No students in batch " << batchName << ".\n";
            return;
        }
        cout << "Students in Batch " << batchName << ":\n";
        for (const auto &student : students) {
            cout << "- " << student.name << " (" << student.rollNumber << ")\n";
        }
    }


    void markAttendance() {
        system("cls");
        string batchName, date;
        cout << "Enter Batch Name: ";
        cin.ignore();
        getline(cin, batchName);
        if (batches.find(batchName) == batches.end()) {
            cout << "Batch not found.\n";
            return;
        }
        cout << "Enter Date (YYYY-MM-DD): ";
        getline(cin, date);

        const auto &students = batches[batchName];
        if (students.empty()) {
            cout << "No students in batch " << batchName << " to mark attendance.\n";
            return;
        }

        vector<string> absentees;
        cout << "Enter Roll Numbers of Absentees (type 'done' to finish):\n";
        while (true) {
            string rollNumber;
            cin >> rollNumber;
            if (rollNumber == "done") break;
            absentees.push_back(rollNumber);
        }


        string fileName = batchName + "_" + date + ".csv";
        ofstream attendanceFile(fileName);
        attendanceFile << "Date: " << date << "\nBatch: " << batchName << "\n\n";
        attendanceFile << "Roll Number,Name,Attendance\n";

        for (const auto &student : students) {
            string status = "Present";
            for (const auto &absentRoll : absentees) {
                if (student.rollNumber == absentRoll) {
                    status = "Absent";
                    break;
                }
            }
            attendanceFile << student.rollNumber << "," << student.name << "," << status << "\n";
        }

        attendanceFile.close();
        cout << "Attendance marked and saved to file " << fileName << ".\n";
    }
};


int main() {
    AttendanceManagementSystem attendanceSystem;
    int choice;

    do {
        system("cls");
        cout << "\n\t\t\t--- Attendance Management System ---\n\n\n";
        cout << "1. Create Batch\n";
        cout << "2. List Batches\n";
        cout << "3. Delete Batch\n";
        cout << "4. Add Student\n";
        cout << "5. View Students\n";
        cout << "6. Mark Attendance\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1: attendanceSystem.createBatch(); break;
            case 2: attendanceSystem.listBatches(); getch(); break;
            case 3: attendanceSystem.deleteBatch(); break;
            case 4: attendanceSystem.addStudent(); break;
            case 5: attendanceSystem.viewStudents(); break;
            case 6: attendanceSystem.markAttendance(); break;
            case 7: cout << "Shutting down the progam!\n"; break;
            default: cout << "Invalid choice.\n";cout<<"\nPress any key to return to the main menu. "; getch();
        }

        if (choice != 7) {
            cout << "\nPress any key to return to the menu";
            
            cin.get();
        }
    } while (choice != 7);

    return 0;
}
