#pragma once
#include "Base.h"

class Keeper {
    using Ptr = std::unique_ptr<Base>;
    std::unique_ptr<Ptr[]> data;
    int count = 0, capacity;
    void check(int index) const;
public:
    Keeper();
    explicit Keeper(int reserve);
    Keeper(const Keeper& other);
    ~Keeper();
    Keeper& operator=(Keeper other);
    void swap(Keeper& other) noexcept;
    int size() const;
    const Base& operator[](int index) const;
    void insert(int index, Ptr item);
    void erase(int index);
    void replace(int index, Ptr item);
    void save(const fs::path& path) const;
    void load(const fs::path& path);
};
std::unique_ptr<Base> create(int kind);
