#include <iostream>
#include <string>
#include "database.h"
#include "student.h"

void displayMenu() {
    std::cout << "\n===============================\n";
    std::cout << "   STUDENT MANAGEMENT SYSTEM   \n";
    std::cout << "===============================\n";
    std::cout << "1. Add Student\n";
    std::cout << "2. Update Student\n";
    std::cout << "3. Remove Student\n";
    std::cout << "4. Exit\n";
    std::cout << "Enter your choice (1-4): ";
}

int main() {
    Database db("students");
    int choice;

    do {
        displayMenu();
        std::cin >> choice;

        // non-numeric input error handling
        if (std::cin.fail()) {
            std::cin.clear(); 
            std::cin.ignore(10000, '\n'); 
            std::cout << "Invalid input. Please enter a number between 1 and 4.\n";
            continue;
        }

        switch (choice) {
            case 1: {
                Student s;
                std::cout << "Enter Student ID: ";
                std::cin >> s.id;
                
                std::cin.ignore(); // flush newline after reading numeric ID
                std::cout << "Enter Student Name: ";
                std::getline(std::cin, s.name); 

                std::cout << "Enter Grade: ";
                std::cin >> s.grade;
                std::cout << "Enter GPA: ";
                std::cin >> s.gpa;

                db.addStudent(s);
                std::cout << "Student added successfully!\n";
                break;
            }
            case 2: {
                int targetId;
                std::cout << "Enter the ID of the student to update: ";
                std::cin >> targetId;

                Student s;
                s.id = targetId; 

                std::cin.ignore(); // flush  newline after reading numeric targetId
                std::cout << "Enter New Student Name: ";
                std::getline(std::cin, s.name);

                std::cout << "Enter New Grade: ";
                std::cin >> s.grade;
                std::cout << "Enter New GPA: ";
                std::cin >> s.gpa;

                db.updateStudent(targetId, s);
                std::cout << "Update process complete.\n";
                break;
            }
            case 3: {
                int targetId;
                std::cout << "Enter the ID of the student to remove: ";
                std::cin >> targetId;
                
                db.removeStudent(targetId);
                std::cout << "Removal process complete.\n";
                break;
            }
            case 4:
                std::cout << "Exiting....\n";
                break;
            default:
                std::cout << "Invalid choice! Please pick an option from 1 to 4.\n";
                break;
        }

    } while (choice != 4);

    return 0;
}