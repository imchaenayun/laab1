#include "Student.h"
#include <iomanip>
#include <sstream>
#include <cmath>
#include <climits>

Student::Student() {
    trace(L"Student", L"конструктор без параметров", this);
}

Student::Student(const Text& fullName,
        const Text& newGroup,
        const Text& newMajor,
        int newYear,
        double newGrade) : Base(fullName) {
    setGroup(newGroup);
    setMajor(newMajor);
    setYear(newYear);
    setGrade(newGrade);
    trace(L"Student", L"конструктор с параметрами", this);
}

Student::Student(const Student& other) : Base(other),
    group(other.group),
    major(other.major),
    year(other.year),
    grade(other.grade) {
    trace(L"Student", L"конструктор копирования", this);
}

Student::~Student() {
    trace(L"Student", L"деструктор", this);
}

const Text& Student::getGroup() const { return group; }
void Student::setGroup(const Text& value) {
    group = checked(value);
}

const Text& Student::getMajor() const { return major; }
void Student::setMajor(const Text& value) {
    major = checked(value);
}

int Student::getYear() const { return year; }
void Student::setYear(int value) {
    if (value < 1)
        throw std::invalid_argument(
            "Номер курса должен быть не меньше 1.");
    year = value;
}

double Student::getGrade() const { return grade; }
void Student::setGrade(double value) {
    if (!std::isfinite(value) || value < 0 || value > 5)
        throw std::invalid_argument(
            "Средний балл должен быть от 0 до 5.");
    grade = value;
}

std::unique_ptr<Base> Student::clone() const {
    return std::make_unique<Student>(*this);
}

void Student::edit() {
    setName(ask(L"ФИО"));
    setGroup(ask(L"Группа"));
    setMajor(ask(L"Специальность"));
    setYear(parseInt(ask(L"Курс"), 1, INT_MAX));
    Text s = ask(L"Средний балл (от 0 до 5)");
    for (auto& c : s) if (c == L',') c = L'.';
    double value;
    std::wistringstream in(s);
    if (!(in >> value) || !(in >> std::ws).eof())
        throw std::invalid_argument(
            "Введите средний балл числом, например 4,5.");
    setGrade(value);
}

void Student::print(std::wostream& out) const {
    out << L"Студент, " << getName()
        << L", группа = " << group
        << L", специальность = " << major
        << L", курс = " << year
        << L", средний балл = " << grade;
}

void Student::save(std::wostream& out) const {
    out << L"1 " << std::quoted(getName())
        << L' ' << std::quoted(group)
        << L' ' << std::quoted(major)
        << L' ' << year
        << L' ' << std::setprecision(17) << grade
        << L'\n';
}

void Student::load(std::wistream& in) {
    Text fullName;
    if (!(in >> std::quoted(fullName)
             >> std::quoted(group)
             >> std::quoted(major)
             >> year
             >> grade))
        throw std::runtime_error(
            "Не удалось прочитать данные студента.");
    setName(fullName);
    setGroup(group);
    setMajor(major);
    setYear(year);
    setGrade(grade);
}
