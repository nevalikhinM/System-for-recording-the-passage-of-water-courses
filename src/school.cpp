#include "school.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

const char* stageName(Stage stage) {
    switch (stage) {
        case Stage::Theory: return "Theory";
        case Stage::Driving: return "Practical driving";
    }
    throw std::invalid_argument("Unknown stage.");
}

Student::Student(int id, std::string name) : id_(id), name_(std::move(name)) {}

void Student::requireStage(Stage requested) const {
    if (requested != stage_) {
        throw std::logic_error(std::string("Action unavailable. Current stage: ") + stageName(stage_) + ".");
    }
}

void Student::record(Stage subject, bool passed) {
    requireStage(subject);
    if (subject != Stage::Theory) throw std::logic_error("A theory result is required.");
    history_.push_back({subject, passed});
    if (passed) stage_ = Stage::Driving;
}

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
