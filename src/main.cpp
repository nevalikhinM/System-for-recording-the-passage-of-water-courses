#include "school.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#ifdef _WIN32
#include <windows.h>
#endif

namespace {
std::string readLine(const char* prompt) {
    std::cout << prompt << std::flush;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw std::ios_base::failure("EOF");
    }
    return line;
}

int readNumber(const char* prompt, int minimum, int maximum) {
    while (true) {
        std::istringstream input(readLine(prompt));
        int number;
        char extra;
        if (input >> number && !(input >> extra) && number >= minimum && number <= maximum) {
            return number;
        }
        std::cout << "Enter a whole number from " << minimum << " to " << maximum << ".\n";
    }
}

Student& selectStudent(DrivingSchool& school) {
    const int id = readNumber("Student ID: ", 1, 999999999);
    Student* student = school.find(id);
    if (!student) {
        throw std::invalid_argument("No student has that ID.");
    }
    return *student;
}

void printStudent(const Student& student) {
    std::cout << "#" << student.id() << "  " << student.name()
              << "  |  " << stageName(student.stage()) << '\n';
}

void printCard(const Student& student) {
    printStudent(student);
    if (student.history().empty()) std::cout << "No attempts recorded yet.\n";
    int number = 0;
    for (const auto& attempt : student.history()) {
        std::cout << "  " << ++number << ". " << stageName(attempt.stage)
                  << (attempt.passed ? " - Passed\n" : " - Failed\n");
    }
}

void recordResult(Student& student, Stage subject) {
    student.requireStage(subject);
    printStudent(student);
    const int result = readNumber("1 - Pass, 2 - Fail, 0 - Back: ", 0, 2);
    if (result == 0) return;
    student.record(subject, result == 1);
    if (result == 2) std::cout << "Failed. A retake is required.\n";
    std::cout << "Current stage: " << stageName(student.stage()) << ".\n";
}

void issueAdmission(Student& student) {
    student.requireStage(Stage::AwaitingAdmission);
    printStudent(student);
    if (readNumber("Confirm admission? 1 - Yes, 0 - Back: ", 0, 1) == 1) {
        student.admit();
        printStudent(student);
    }
}

void run(DrivingSchool& school) {
    while (true) {
        std::cout << "\nDRIVING SCHOOL\n"
                     "1. Enroll a student\n"
                     "2. List students by progress\n"
                     "3. View a student record\n"
                     "4. Record a theory result\n"
                     "5. Record a driving result\n"
                     "6. Record an internal exam result\n"
                     "7. Confirm admission to the service center exam\n"
                     "0. Exit\n";
        try {
            switch (readNumber("Your choice: ", 0, 7)) {
                case 0: return;
                case 1: {
                    const int id = school.enroll(readLine("Full name: "));
                    std::cout << "Student enrolled. Student ID: " << id << ".\n";
                    break;
                }
                case 2:
                    if (school.students().empty()) std::cout << "No students enrolled yet.\n";
                    for (const auto* student : school.byProgress()) printStudent(*student);
                    break;
                case 3: printCard(selectStudent(school)); break;
                case 4: recordResult(selectStudent(school), Stage::Theory); break;
                case 5: recordResult(selectStudent(school), Stage::Driving); break;
                case 6: recordResult(selectStudent(school), Stage::Exam); break;
                case 7: issueAdmission(selectStudent(school)); break;
            }
        } catch (const std::logic_error& error) {
            std::cout << error.what() << '\n';
        }
    }
}
} // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    DrivingSchool school;
    try {
        run(school);
    } catch (const std::ios_base::failure&) {
        std::cout << '\n';
    }
}
