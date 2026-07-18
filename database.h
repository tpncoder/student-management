#ifndef DATABASE_H
#define DATABASE_H

#include <string>
#include <vector>
#include "student.h"

class Database {
private:
    std::string fileName;
    std::vector<Student> loadStudents();
    int findStudent(int id, const std::vector<Student>& students);
    void write_students(const std::vector<Student>& students);
public:
    Database(std::string file);
    void addStudent(const Student& student);
    void updateStudent(int id, const Student& updStudent);
    void removeStudent(int id);
};

#endif