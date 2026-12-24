#pragma once
#include "Base.h"

class Admin final : public Base {
    Text job;
    Text phone;
    Text area;
public:
    Admin();
    Admin(const Text& fullName,
        const Text& newJob,
        const Text& newPhone,
        const Text& newArea);
    Admin(const Admin& other);
    ~Admin() override;
    const Text& getJob() const;
    void setJob(const Text& value);
    const Text& getPhone() const;
    void setPhone(const Text& value);
    const Text& getArea() const;
    void setArea(const Text& value);
    std::unique_ptr<Base> clone() const override;
    void edit() override;
    void print(std::wostream& out) const override;
    void save(std::wostream& out) const override;
    void load(std::wistream& in) override;
};
