#pragma once
#include "Base.h"

class Student final : public Base {
    Text group;
    Text major;
    int year = 1;
    double grade = 0;
public:
    Student();
    Student(const Text& fullName,
        const Text& newGroup,
        const Text& newMajor,
        int newYear,
        double newGrade);
    Student(const Student& other);
    ~Student() override;
    const Text& getGroup() const;
    void setGroup(const Text& value);
    const Text& getMajor() const;
    void setMajor(const Text& value);
    int getYear() const;
    void setYear(int value);
    double getGrade() const;
    void setGrade(double value);
    std::unique_ptr<Base> clone() const override;
    void edit() override;
    void print(std::wostream& out) const override;
    void save(std::wostream& out) const override;
    void load(std::wistream& in) override;
};
