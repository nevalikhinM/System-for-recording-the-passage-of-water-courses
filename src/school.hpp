#pragma once

#include <string>
#include <vector>

class Student {
public:
    Student(int id, std::string name);
    int id() const { return id_; }
    const std::string& name() const { return name_; }

private:
    int id_;
    std::string name_;
};

class DrivingSchool {
public:
    int enroll(const std::string& name);
    Student* find(int id);
    const std::vector<Student>& students() const { return students_; }

private:
    std::vector<Student> students_;
};
