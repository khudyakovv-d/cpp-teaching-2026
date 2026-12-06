#include "check.h"

#include <exception>
#include <iostream>
#include <stdexcept>

class StudentId {
public:
    explicit StudentId(int value) : value_(value) {
        if (value <= 0) {
            throw std::invalid_argument("student id must be positive");
        }
    }
    int value() const { return value_; }

private:
    int value_;
};

class ExamId {
public:
    explicit ExamId(int value) : value_(value) {
        if (value <= 0) {
            throw std::invalid_argument("exam id must be positive");
        }
    }
    int value() const { return value_; }

private:
    int value_;
};

// Учебная запись о регистрации; проверку мест и повторных записей не моделируем.
class Registration {
public:
    Registration(StudentId student, ExamId exam) : student_(student), exam_(exam) {}
    StudentId student() const { return student_; }
    ExamId exam() const { return exam_; }

private:
    StudentId student_;
    ExamId exam_;
};

int main() {
    try {
        StudentId student{17};
        ExamId exam{42};
        Registration registration{student, exam};
        // Registration swapped{exam, student}; // Несовместимые типы аргументов.
        // Registration untyped{17, 42};       // Конструкторы explicit.
        check(registration.student().value() == 17 && registration.exam().value() == 42,
              "registration must preserve both identifiers");
        std::cout << "student " << registration.student().value()
                  << ", exam " << registration.exam().value() << '\n';
        bool rejected = false;
        try {
            StudentId invalid{0};
        } catch (const std::invalid_argument&) {
            rejected = true;
        }
        check(rejected, "invalid id must be rejected at runtime");
        std::cout << std::boolalpha << "zero id rejected: " << rejected << '\n';
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
