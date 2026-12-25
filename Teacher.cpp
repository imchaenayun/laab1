#include "Teacher.h"
#include <iomanip>

Teacher::Teacher() {
    trace(L"Teacher", L"конструктор без параметров", this);
}

Teacher::Teacher(const Text& fullName,
        const Text& newGroups,
        const Text& newSubjects) : Base(fullName) {
    setGroups(newGroups);
    setSubjects(newSubjects);
    trace(L"Teacher", L"конструктор с параметрами", this);
}

Teacher::Teacher(const Teacher& other) : Base(other),
    groups(other.groups),
    subjects(other.subjects) {
    trace(L"Teacher", L"конструктор копирования", this);
}

Teacher::~Teacher() {
    trace(L"Teacher", L"деструктор", this);
}

const Text& Teacher::getGroups() const { return groups; }
void Teacher::setGroups(const Text& value) {
    groups = checked(value);
}

const Text& Teacher::getSubjects() const { return subjects; }
void Teacher::setSubjects(const Text& value) {
    subjects = checked(value);
}

std::unique_ptr<Base> Teacher::clone() const {
    return std::make_unique<Teacher>(*this);
}

void Teacher::edit() {
    setName(ask(L"ФИО"));
    setGroups(ask(L"Группы через запятую"));
    setSubjects(ask(L"Предметы через запятую"));
}

void Teacher::print(std::wostream& out) const {
    out << L"Преподаватель, " << getName()
        << L", группы = " << groups
        << L", предметы = " << subjects;
}

void Teacher::save(std::wostream& out) const {
    out << L"2 " << std::quoted(getName())
        << L' ' << std::quoted(groups)
        << L' ' << std::quoted(subjects)
        << L'\n';
}

void Teacher::load(std::wistream& in) {
    Text fullName;
    if (!(in >> std::quoted(fullName)
             >> std::quoted(groups)
             >> std::quoted(subjects)))
        throw std::runtime_error(
            "Не удалось прочитать данные преподавателя.");
    setName(fullName);
    setGroups(groups);
    setSubjects(subjects);
}
