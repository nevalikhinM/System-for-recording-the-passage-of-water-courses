#include "school.hpp"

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
    const int first = school.enroll("  Emma Carter  ");
    const int second = school.enroll("Emma Carter");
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

int main() {
    try {
        testEnrollment();
        testTheory();
        std::cout << "OK\n";
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
