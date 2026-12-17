#include <iostream>
#include <string>
#include <map>
#include <Windows.h> 
#pragma execution_character_set("utf-8")
using namespace std;

// одежда
struct Clothing {
    string name;
    string size;
    int count;

    void input() {
        cout << "Название: ";
        getline(cin >> ws, name);
        cout << "Размер: ";
        cin >> size;
        cout << "Количество: ";
        cin >> count;
    }

    void print() {
        cout << name << ", размер: " << size << ", кол-во: " << count << " шт.\n";
    }
};

// текстиль (ткани, единица - рулон)
struct Textile {
    string name;
    string material;
    int count;

    void input() {
        cout << "Название: ";
        getline(cin >> ws, name);
        cout << "Материал: ";
        getline(cin >> ws, material);
        cout << "Количество: ";
        cin >> count;
    }

    void print() {
        cout << name << ", материал: " << material << ", кол-во: " << count << " рул.\n";
    }
};

// шаблонный склад, ключ - id товара
template <typename T>
class Warehouse {
private:
    map<int, T> items;
    int nextId = 1;

    // спрашиваем id и возвращаем итератор на товар
    auto findById() {
        int id;
        cout << "Введите ID: ";
        cin >> id;
        auto it = items.find(id);
        if (it == items.end()) {
            cout << "Товар не найден\n";
        }
        return it;
    }

public:
    void add() {
        T item;
        item.input();
        items[nextId] = item;
        cout << "Товар добавлен, ID = " << nextId << "\n";
        nextId++;
    }

    void showAll() {
        if (items.empty()) {
            cout << "Склад пуст\n";
        }
        for (auto it = items.begin(); it != items.end(); ++it) {
            cout << "ID " << it->first << ": ";
            it->second.print();
        }
    }

    void update() {
        auto it = findById();
        if (it != items.end()) {
            it->second.input();
            cout << "Товар изменён\n";
        }
    }

    void remove() {
        auto it = findById();
        if (it != items.end()) {
            items.erase(it);
            cout << "Товар удалён\n";
        }
    }

    void takeOne() {
        auto it = findById();
        if (it != items.end()) {
            if (it->second.count > 0) {
                it->second.count--;
                cout << "Выдана 1 ед., осталось: " << it->second.count << "\n";
            }
            else {
                cout << "Товар закончился\n";
            }
        }
    }

    void addCount() {
        auto it = findById();
        if (it != items.end()) {
            int amount;
            cout << "Сколько добавить: ";
            cin >> amount;
            it->second.count += amount;
            cout << "Теперь на складе: " << it->second.count << "\n";
        }
    }
};

// меню одного раздела склада
template <typename T>
void menu(Warehouse<T>& warehouse) {
    int choice;
    do {
        cout << "\n1. Добавить товар\n";
        cout << "2. Показать все товары\n";
        cout << "3. Изменить товар\n";
        cout << "4. Удалить товар\n";
        cout << "5. Забрать одну единицу\n";
        cout << "6. Увеличить количество\n";
        cout << "0. Назад\n";
        cout << "Выбор: ";
        cin >> choice;

        switch (choice) {
        case 1: warehouse.add(); break;
        case 2: warehouse.showAll(); break;
        case 3: warehouse.update(); break;
        case 4: warehouse.remove(); break;
        case 5: warehouse.takeOne(); break;
        case 6: warehouse.addCount(); break;
        }
    } while (choice != 0);
}

int main() {
    SetConsoleCP(65001); // устанавливаем кодировку входящего потока данных на UTF-8 
    SetConsoleOutputCP(65001); // устанавливаем кодировку исходящего потока данных на UTF-8а

    Warehouse<Clothing> clothes;
    Warehouse<Textile> textiles;

    int choice;
    do {
        cout << "\n=== Склад текстиля и одежды ===\n";
        cout << "1. Одежда\n";
        cout << "2. Текстиль\n";
        cout << "0. Выход\n";
        cout << "Выбор: ";
        cin >> choice;

        switch (choice) {
        case 1: menu(clothes); break;
        case 2: menu(textiles); break;
        }
    } while (choice != 0);

    return 0;
}