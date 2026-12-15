#pragma once

#include <string>
#include <vector>

enum class Stage { Theory, Driving, Exam, AwaitingAdmission, Admitted };

const char* stageName(Stage stage);

struct Attempt {
    Stage stage;
    bool passed;
};

class Student {
public:
    Student(int id, std::string name);
    int id() const { return id_; }
    const std::string& name() const { return name_; }
    Stage stage() const { return stage_; }
    const std::vector<Attempt>& history() const { return history_; }
    void requireStage(Stage requested) const;
    void record(Stage subject, bool passed);
    void admit();

private:
    int id_;
    std::string name_;
    Stage stage_ = Stage::Theory;
    std::vector<Attempt> history_;
};

class DrivingSchool {
public:
    Student& enroll(const std::string& name);
    Student* find(int id);
    const std::vector<Student>& students() const { return students_; }
    std::vector<const Student*> byProgress() const;

private:
    std::vector<Student> students_;
};
