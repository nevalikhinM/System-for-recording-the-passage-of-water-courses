#include "school.hpp"
#include "storage.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>

void check(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

template<class Action>
void expectRejection(Action action) {
    try {
        action();
    } catch (const std::logic_error&) {
        return;
    }
    throw std::runtime_error("Expected the action to be rejected");
}

void testEnrollment() {
    DrivingSchool school;
    check(school.students().empty(), "The initial list should be empty");
    expectRejection([&] { school.enroll(" \t "); });
    expectRejection([&] { school.enroll("a\nb"); });
    const int first = school.enroll("  Emma Carter  ").id();
    const int second = school.enroll("Emma Carter").id();
    check(first == 1 && second == 2, "Incorrect student IDs");
    check(school.find(first)->name() == "Emma Carter", "Leading or trailing spaces were not trimmed");
    check(!school.find(0) && !school.find(3), "Unknown ID matched a student");
}

void testTheory() {
    Student student(1, "Emma Carter");
    check(student.stage() == Stage::Theory, "Training must start with theory");
    expectRejection([&] { student.record(Stage::Driving, true); });
    student.record(Stage::Theory, false);
    check(student.stage() == Stage::Theory, "A failed attempt must leave the stage unchanged");
    student.record(Stage::Theory, true);
    check(student.stage() == Stage::Driving, "Practical driving must follow theory");
    expectRejection([&] { student.record(Stage::Theory, true); });
    check(student.history().size() == 2 && !student.history()[0].passed &&
          student.history()[1].passed, "Incorrect attempt history");
}

void testDrivingAndOrder() {
    DrivingSchool school;
    school.enroll("Iris");
    school.enroll("Mary");
    school.enroll("Daniel");
    Student& student = *school.find(2);
    expectRejection([&] { student.record(Stage::Driving, true); });
    student.record(Stage::Theory, true);
    student.record(Stage::Driving, false);
    check(student.stage() == Stage::Driving, "A driving retake is required");
    expectRejection([&] { student.record(Stage::Exam, true); });
    student.record(Stage::Driving, true);
    check(student.stage() == Stage::Exam, "The internal exam should follow driving");
    check(student.history().size() == 3, "Rejected actions must not count as attempts");
    const auto sorted = school.byProgress();
    check(sorted[0]->id() == 2 && sorted[1]->id() == 1 && sorted[2]->id() == 3,
          "Incorrect order in the progress list");
    check(school.students()[0].id() == 1 && school.find(1)->stage() == Stage::Theory,
          "Other student records changed");
}

void testExamAndAdmission() {
    Student student(1, "Daniel");
    expectRejection([&] { student.admit(); });
    expectRejection([&] { student.record(Stage::Exam, true); });
    student.record(Stage::Theory, true);
    expectRejection([&] { student.admit(); });
    student.record(Stage::Driving, true);
    expectRejection([&] { student.admit(); });
    student.record(Stage::Exam, false);
    check(student.stage() == Stage::Exam, "The internal exam must be retaken");
    expectRejection([&] { student.admit(); });
    student.record(Stage::Exam, true);
    check(student.stage() == Stage::AwaitingAdmission, "Admission should be pending");
    expectRejection([&] { student.record(Stage::Exam, false); });
    student.admit();
    check(student.stage() == Stage::Admitted, "Admission was not granted");
    expectRejection([&] { student.admit(); });
    for (Stage subject : {Stage::Theory, Stage::Driving, Stage::Exam, Stage::Admitted}) {
        expectRejection([&] { student.record(subject, true); });
    }
    check(student.history().size() == 4, "Unexpected attempts in the record");
}

void testStorage() {
    const auto path = std::filesystem::path("test_data.txt");
    DrivingSchool school;
    school.enroll("Elizabeth \"Liz\" Ford");
    school.enroll("Daniel");
    school.find(1)->record(Stage::Theory, false);
    auto& student = *school.find(2);
    student.record(Stage::Theory, true);
    student.record(Stage::Driving, true);
    student.record(Stage::Exam, true);
    student.admit();
    saveSchool(school, path);
    auto restored = loadSchool(path);
    check(restored.students().size() == 2, "Some students were not restored");
    check(restored.find(1)->name() == school.find(1)->name(), "Quotation marks in a name were lost");
    check(!restored.find(1)->history().at(0).passed, "A failed attempt was lost");
    check(restored.find(2)->stage() == Stage::Admitted, "Admission was lost");
    check(restored.enroll("Iris").id() == 3, "Incorrect ID after loading");

    for (const auto* data : {"", "bad header", "DRIVING_SCHOOL 1\n\"Student\" T+ E+",
                             "DRIVING_SCHOOL 1\n\"Student\" A", "DRIVING_SCHOOL 1\n\"Student\" X+"}) {
        std::ofstream(path) << data;
        bool rejected = false;
        try {
            loadSchool(path);
        } catch (const std::runtime_error&) {
            rejected = true;
        }
        check(rejected, "Invalid file accepted");
    }
    std::filesystem::remove(path);
}

int main() {
    try {
        testEnrollment();
        testTheory();
        testDrivingAndOrder();
        testExamAndAdmission();
        testStorage();
        std::cout << "OK\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
