#include "Keeper.h"

void command(Keeper& list, int key) {
    if (key == 1) {
        int kind = number(L"1. Студент, 2. Преподаватель, 3. Сотрудник",
                          1, 3);
        int i = number(L"Позиция", 1, list.size() + 1) - 1;
        auto item = create(kind);
        item->edit();
        list.insert(i, std::move(item));
        wcout << L"Запись добавлена.\n";
    } else if (key == 2) {
        if (!list.size()) wcout << L"Список пуст.\n";
        for (int i = 0; i < list.size(); ++i)
            wcout << i+1 << L". " << list[i] << L'\n';
    } else if (key == 3) {
        int i = number(L"Номер записи", 1, list.size()) - 1;
        wcout << list[i] << L"\nВведите новые данные.\n";
        auto copy = list[i].clone();
        copy->edit();
        list.replace(i, std::move(copy));
        wcout << L"Запись изменена.\n";
    } else if (key == 4) {
        list.erase(number(L"Номер записи", 1, list.size()) - 1);
        wcout << L"Запись удалена.\n";
    } else if (key == 5) {
        fs::path file(ask(L"Путь к файлу для сохранения"));
        if (fs::exists(file) &&
            !number(L"Перезаписать файл? 1 (да), 0 (нет)", 0, 1)) return;
        list.save(file);
        wcout << L"Сохранено записей: " << list.size() << L'\n';
    } else if (key == 6) {
        fs::path file(ask(L"Путь к файлу со списком"));
        if (list.size() &&
            !number(L"Заменить текущий список? 1 (да), 0 (нет)", 0, 1)) return;
        list.load(file);
        wcout << L"Загружено записей: " << list.size() << L'\n';
    } else {
        int i = number(L"Номер записи", 1, list.size()) - 1;
        list.insert(list.size(), list[i].clone());
        wcout << L"Копия добавлена в конец списка.\n";
    }
}

int main() {
    console();
    Keeper list;
    while (true) {
        wcout << L"\nВУЗ. Записей: " << list.size()
              << L"\n1 Добавить   2 Показать   3 Изменить   4 Удалить"
              << L"\n5 Сохранить  6 Загрузить  7 Копировать  0 Выход\n";
        try {
            int key = number(L"Команда", 0, 7);
            if (!key) break;
            command(list, key);
        } catch (const std::exception& e) {
            if (!wcin) break;
            error(e);
        }
    }
}
