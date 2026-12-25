#include "Keeper.h"
#include "Student.h"
#include "Teacher.h"
#include "Admin.h"
#include <sstream>
#include <climits>

std::unique_ptr<Base> create(int kind) {
    switch (kind) {
        case 1: return std::make_unique<Student>();
        case 2: return std::make_unique<Teacher>();
        case 3: return std::make_unique<Admin>();
        default: throw std::invalid_argument("Неизвестный тип записи.");
    }
}

Keeper::Keeper() : capacity(0) {
    trace(L"Keeper", L"конструктор без параметров", this);
}

Keeper::Keeper(int reserve) : capacity(reserve) {
    if (reserve < 0)
        throw std::invalid_argument(
            "Размер списка не может быть отрицательным.");
    data = std::make_unique<Ptr[]>(capacity);
    trace(L"Keeper", L"конструктор с параметрами", this);
}

Keeper::Keeper(const Keeper& other) : capacity(other.count) {
    data = std::make_unique<Ptr[]>(capacity);
    for (; count < other.count; ++count)
        data[count] = other[count].clone();
    trace(L"Keeper", L"конструктор копирования", this);
}

Keeper::~Keeper() {
    trace(L"Keeper", L"деструктор", this);
}

void Keeper::swap(Keeper& other) noexcept {
    data.swap(other.data);
    std::swap(count, other.count);
    std::swap(capacity, other.capacity);
}

Keeper& Keeper::operator=(Keeper other) {
    swap(other);
    return *this;
}

int Keeper::size() const { return count; }

void Keeper::check(int i) const {
    if (i < 0 || i >= count)
        throw std::out_of_range("В списке нет записи с таким номером.");
}

const Base& Keeper::operator[](int i) const {
    check(i);
    return *data[i];
}

void Keeper::insert(int i, Ptr item) {
    if (!item || i < 0 || i > count)
        throw std::invalid_argument(
            "Не удалось добавить запись на эту позицию.");
    if (count == capacity) {
        if (capacity > INT_MAX / 2)
            throw std::length_error(
                "Список заполнен. Удалите ненужные записи.");
        int n = capacity ? 2 * capacity : 1;
        auto next = std::make_unique<Ptr[]>(n);
        for (int j = 0; j < count; ++j) next[j] = std::move(data[j]);
        data.swap(next);
        capacity = n;
    }
    for (int j = count; j > i; --j) data[j] = std::move(data[j-1]);
    data[i] = std::move(item);
    ++count;
}

void Keeper::erase(int i) {
    check(i);
    for (int j = i + 1; j < count; ++j)
        data[j-1] = std::move(data[j]);
    data[--count].reset();
}

void Keeper::replace(int i, Ptr item) {
    check(i);
    if (!item)
        throw std::invalid_argument("Нет данных для замены записи.");
    data[i] = std::move(item);
}

void Keeper::save(const fs::path& path) const {
    std::wostringstream out;
    out << L"VUZ1 " << count << L'\n';
    for (int i = 0; i < count; ++i) data[i]->save(out);
    writeText(path, out.str());
}

void Keeper::load(const fs::path& path) {
    std::wistringstream in(readText(path));
    Text magic, line;
    int n;
    if (!(in >> magic >> n) || magic != L"VUZ1" || n < 0 ||
        !std::getline(in, line) || !trim(line).empty())
        throw std::runtime_error(
            "Выберите файл со списком, сохранённый в этой программе.");

    // Старые данные останутся в памяти до проверки последней строки.
    Keeper temp;
    for (int i = 0; i < n; ++i) {
        int kind;
        if (!std::getline(in, line))
            throw std::runtime_error(
                "В файле меньше записей, чем указано в первой строке.");
        std::wistringstream row(line);
        if (!(row >> kind))
            throw std::runtime_error(
                "В начале строки должен стоять номер типа записи.");
        auto obj = create(kind);
        obj->load(row);
        if (!(row >> std::ws).eof())
            throw std::runtime_error("В записи слишком много полей.");
        temp.insert(i, std::move(obj));
    }
    if (!(in >> std::ws).eof())
        throw std::runtime_error(
            "После последней записи в файле остались лишние данные.");
    swap(temp);
}
