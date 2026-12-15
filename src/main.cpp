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
    std::cout << "#" << student.id() << "  " << student.name() << '\n';
}

void run(DrivingSchool& school) {
    while (true) {
        std::cout << "\nDRIVING SCHOOL\n"
                     "1. Enroll a student\n"
                     "2. List students\n"
                     "3. View a student record\n"
                     "0. Exit\n";
        try {
            const int choice = readNumber("Your choice: ", 0, 3);
            if (choice == 0) return;
            if (choice == 1) {
                const int id = school.enroll(readLine("Full name: "));
                std::cout << "Student enrolled. Student ID: " << id << ".\n";
            } else if (choice == 2) {
                if (school.students().empty()) std::cout << "No students enrolled yet.\n";
                for (const auto& student : school.students()) printStudent(student);
            } else {
                printStudent(selectStudent(school));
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
