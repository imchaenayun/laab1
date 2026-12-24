#pragma once
#include "Input.h"
#include <memory>

class Base {
    Text name;
protected:
    Base();
    explicit Base(const Text& fullName);
    Base(const Base& other);
public:
    virtual ~Base();
    const Text& getName() const;
    void setName(const Text& s);
    virtual std::unique_ptr<Base> clone() const = 0;
    virtual void edit() = 0;
    virtual void print(std::wostream& out) const = 0;
    virtual void save(std::wostream& out) const = 0;
    virtual void load(std::wistream& in) = 0;
};
std::wostream& operator<<(std::wostream& out, const Base& person);
