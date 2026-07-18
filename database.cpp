#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <sstream>

using std::getline;

#include "database.h" 

Database::Database(std::string file) {
    fileName = file;
}

/* -------------- HELPER METHODS ------------------- */

int Database::findStudent(int id, const std::vector<Student>& students) {
    for(int i = 0; i < students.size(); i++) {
        if(students[i].id == id) {
            return i;
        }
    }

    std::cerr << "student id not found";
    return -1;
}

std::vector<Student> Database::loadStudents() {
    std::string line;
    std::ifstream file(fileName + ".txt");
    std::vector<Student> students;
    
    while(getline(file, line)) {
        std::istringstream data(line);
        std::string s_id, s_grade, s_gpa, s_name;

        if(getline(data, s_id, ',') && getline(data, s_name, ',') && getline(data, s_grade, ',') && getline(data, s_gpa)) {
            Student s;

            s.id = std::stoi(s_id);
            s.grade = std::stoi(s_grade);
            s.name = s_name;
            s.gpa = std::stod(s_gpa);

            students.push_back(s);
        }
    }

    file.close();

    return students;
}

void Database::write_students(const std::vector<Student>& students) {
    std::ofstream file(fileName + ".txt");

    if(!file.is_open()) { 
        std::cerr << "db file not found";
        return;
    }
    
    for(const auto& student : students) {
        file << student.id << "," << student.name << "," << student.grade << "," << student.gpa << std::endl;
    }

    file.close();
}

/* --------------------------------- */

void Database::addStudent(const Student& student) {
    std::ofstream file(fileName + ".txt", std::ios::app);

    if(!file.is_open()) { 
        std::cerr << "db file not found"; 
        return;
    }

    file << student.id << "," << student.name << "," << student.grade << "," << student.gpa << std::endl;

    file.close();
}

void Database::updateStudent(int id, const Student& updStudent) {
    std::vector<Student> students = loadStudents();

    int index = findStudent(id, students);
    if(index == -1) {
        return;
    }

    students[index] = updStudent;
    write_students(students);
}

void Database::removeStudent(int id) {
    std::vector<Student> students = loadStudents();
    int found_index = findStudent(id, students);

    if(found_index == -1) {
        return;
    }

    students.erase(students.begin() + found_index);
    write_students(students);
}