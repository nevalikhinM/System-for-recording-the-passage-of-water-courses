#include "school.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

Student::Student(int id, std::string name) : id_(id), name_(std::move(name)) {}

int DrivingSchool::enroll(const std::string& name) {
    const auto first = name.find_first_not_of(" \t");
    if (first == std::string::npos || name.find_first_of("\r\n") != std::string::npos) {
        throw std::invalid_argument("Enter a name on one line.");
    }
    const auto last = name.find_last_not_of(" \t");
    const int id = static_cast<int>(students_.size()) + 1;
    students_.emplace_back(id, name.substr(first, last - first + 1));
    return id;
}

Student* DrivingSchool::find(int id) {
    const auto it = std::find_if(students_.begin(), students_.end(),
                                 [id](const Student& s) { return s.id() == id; });
    return it == students_.end() ? nullptr : &*it;
}
