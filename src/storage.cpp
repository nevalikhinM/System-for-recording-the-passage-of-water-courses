#include "storage.hpp"

#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace {
constexpr auto header = "DRIVING_SCHOOL 1";

char subjectCode(Stage stage) {
    switch (stage) {
        case Stage::Theory: return 'T';
        case Stage::Driving: return 'D';
        case Stage::Exam: return 'E';
        default: throw std::logic_error("Unknown assessment type.");
    }
}

// Replay saved results using the same rules as the menu.
void replay(Student& student, const std::string& event) {
    if (event == "A") {
        student.admit();
        return;
    }
    if (event.size() == 2 && (event[1] == '+' || event[1] == '-')) {
        for (const auto stage : {Stage::Theory, Stage::Driving, Stage::Exam}) {
            if (event[0] == subjectCode(stage)) {
                student.record(stage, event[1] == '+');
                return;
            }
        }
    }
    throw std::invalid_argument("Unknown event.");
}
} // namespace

DrivingSchool loadSchool(const std::filesystem::path& path) {
    DrivingSchool school;
    if (!std::filesystem::exists(path)) return school;

    std::ifstream file(path);
    std::string line;
    if (!std::getline(file, line) || line != header) {
        throw std::runtime_error("Could not read the data file header.");
    }

    int number = 1;
    while (std::getline(file, line)) {
        ++number;
        std::istringstream row(line);
        std::string name, event;
        try {
            if (row.peek() != '"' || !(row >> std::quoted(name))) {
                throw std::invalid_argument("Missing name.");
            }
            Student& student = school.enroll(name);
            while (row >> event) replay(student, event);
        } catch (const std::logic_error& error) {
            throw std::runtime_error("Error on line " + std::to_string(number) + ": " + error.what());
        }
    }
    if (file.bad()) throw std::runtime_error("Could not read the data file.");
    return school;
}

void saveSchool(const DrivingSchool& school, const std::filesystem::path& path) {
    auto temp = path;
    temp += ".tmp";
    std::ofstream file(temp);
    file << header << '\n';
    for (const auto& student : school.students()) {
        file << std::quoted(student.name());
        for (const auto& attempt : student.history()) {
            file << ' ' << subjectCode(attempt.stage) << (attempt.passed ? '+' : '-');
        }
        if (student.stage() == Stage::Admitted) file << " A";
        file << '\n';
    }
    file.close();
    if (!file) throw std::runtime_error("Could not write the temporary file.");
    std::filesystem::rename(temp, path);
}
