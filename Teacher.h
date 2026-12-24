#pragma once
#include "Base.h"

class Teacher final : public Base {
    Text groups;
    Text subjects;
public:
    Teacher();
    Teacher(const Text& fullName,
        const Text& newGroups,
        const Text& newSubjects);
    Teacher(const Teacher& other);
    ~Teacher() override;
    const Text& getGroups() const;
    void setGroups(const Text& value);
    const Text& getSubjects() const;
    void setSubjects(const Text& value);
    std::unique_ptr<Base> clone() const override;
    void edit() override;
    void print(std::wostream& out) const override;
    void save(std::wostream& out) const override;
    void load(std::wistream& in) override;
};
