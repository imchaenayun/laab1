#include "Admin.h"
#include <iomanip>

Admin::Admin() {
    trace(L"Admin", L"конструктор без параметров", this);
}

Admin::Admin(const Text& fullName,
        const Text& newJob,
        const Text& newPhone,
        const Text& newArea) : Base(fullName) {
    setJob(newJob);
    setPhone(newPhone);
    setArea(newArea);
    trace(L"Admin", L"конструктор с параметрами", this);
}

Admin::Admin(const Admin& other) : Base(other),
    job(other.job),
    phone(other.phone),
    area(other.area) {
    trace(L"Admin", L"конструктор копирования", this);
}

Admin::~Admin() {
    trace(L"Admin", L"деструктор", this);
}

const Text& Admin::getJob() const { return job; }
void Admin::setJob(const Text& value) {
    job = checked(value);
}

const Text& Admin::getPhone() const { return phone; }
void Admin::setPhone(const Text& value) {
    phone = checked(value);
}

const Text& Admin::getArea() const { return area; }
void Admin::setArea(const Text& value) {
    area = checked(value);
}

std::unique_ptr<Base> Admin::clone() const {
    return std::make_unique<Admin>(*this);
}

void Admin::edit() {
    setName(ask(L"ФИО"));
    setJob(ask(L"Должность"));
    setPhone(ask(L"Телефон"));
    setArea(ask(L"Область ответственности"));
}

void Admin::print(std::wostream& out) const {
    out << L"Сотрудник администрации, " << getName()
        << L", должность = " << job
        << L", телефон = " << phone
        << L", область ответственности = " << area;
}

void Admin::save(std::wostream& out) const {
    out << L"3 " << std::quoted(getName())
        << L' ' << std::quoted(job)
        << L' ' << std::quoted(phone)
        << L' ' << std::quoted(area)
        << L'\n';
}

void Admin::load(std::wistream& in) {
    Text fullName;
    if (!(in >> std::quoted(fullName)
             >> std::quoted(job)
             >> std::quoted(phone)
             >> std::quoted(area)))
        throw std::runtime_error(
            "Не удалось прочитать данные сотрудника.");
    setName(fullName);
    setJob(job);
    setPhone(phone);
    setArea(area);
}
