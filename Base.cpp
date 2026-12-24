#include "Base.h"

Base::Base() {
    trace(L"Base", L"конструктор без параметров", this);
}

Base::Base(const Text& fullName) : name(checked(fullName)) {
    trace(L"Base", L"конструктор с параметрами", this);
}

Base::Base(const Base& other) : name(other.name) {
    trace(L"Base", L"конструктор копирования", this);
}

Base::~Base() {
    trace(L"Base", L"деструктор", this);
}

const Text& Base::getName() const { return name; }
void Base::setName(const Text& s) { name = checked(s); }

std::wostream& operator<<(std::wostream& out, const Base& person) {
    person.print(out);
    return out;
}
