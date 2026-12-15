#include "school.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

const char* stageName(Stage stage) {
    switch (stage) {
        case Stage::Theory: return "Theory";
        case Stage::Driving: return "Practical driving";
        case Stage::Exam: return "Internal exam";
        case Stage::AwaitingAdmission: return "Exam passed, awaiting admission";
        case Stage::Admitted: return "Admitted to the service center exam";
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
    Stage next;
    switch (subject) {
        case Stage::Theory: next = Stage::Driving; break;
        case Stage::Driving: next = Stage::Exam; break;
        case Stage::Exam: next = Stage::AwaitingAdmission; break;
        default: throw std::logic_error("This stage does not accept a result.");
    }
    history_.push_back({subject, passed});
    if (passed) stage_ = next;
}

void Student::admit() {
    requireStage(Stage::AwaitingAdmission);
    stage_ = Stage::Admitted;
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

std::vector<const Student*> DrivingSchool::byProgress() const {
    std::vector<const Student*> sorted;
    for (const auto& student : students_) sorted.push_back(&student);
    // Keep students at the same stage in enrollment order.
    std::stable_sort(sorted.begin(), sorted.end(), [](const Student* a, const Student* b) {
        return a->stage() > b->stage();
    });
    return sorted;
}
