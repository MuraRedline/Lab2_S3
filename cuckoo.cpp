#include "cuckoo.h"

// Создание пустой таблицы кукушки
CuckooHashTable::CuckooHashTable(int cap) {
    entries = nullptr;
    capacity = cap;
    size = 0;
    restructures = 0;
    seed = 1;
    // Ячейки таблицы изначально свободны
    if (cap <= 0) {
        throw string("Вместимость должна быть положительной.");
    }
    entries = new CuckooEntry[capacity]();
}

// Удаление таблицы кукушки
CuckooHashTable::~CuckooHashTable() {
    // Освобождаем массив ячеек целиком
    delete[] entries;
}

// Вычисление позиции ключа по кодам его символов
int cuckooHash(const string& key, int capacity, unsigned int seed, int number) {
    unsigned long long hash = 0;
    // number выбирает одну из двух функций, seed меняет их при перестроении
    int multiplier = 31 + 2 * number + 2 * (seed % 100);
    for (unsigned char ch : key) {
        // На каждом шаге добавляем очередной символ и ограничиваем индекс
        hash = (hash * multiplier + ch) % capacity;
    }
    return static_cast<int>(hash);
}

// Получение двух возможных позиций ключа
void cuckooPositions(const string& key, int capacity, unsigned int seed, int& first, int& second) {
    // Каждый ключ получает две возможные позиции
    first = cuckooHash(key, capacity, seed, 1);
    second = cuckooHash(key, capacity, seed, 2);
    if (first == second && capacity > 1) {
        second = (second + 1) % capacity;
    }
}

// Вставка с вытеснением. При цикле entry хранит последний вытесненный элемент
bool placeCuckooEntry(CuckooEntry* entries, int capacity, unsigned int seed, CuckooEntry& entry) {
    // Вытесненный ключ переходит в свою другую позицию
    int first, second;
    cuckooPositions(entry.key, capacity, seed, first, second);
    int index = first;
    for (int step = 0; step < capacity * 2; step++) {
        if (!entries[index].occupied) {
            entries[index] = entry;
            return true;
        }
        CuckooEntry temp = entries[index];
        entries[index] = entry;
        entry = temp;
        cuckooPositions(entry.key, capacity, seed, first, second);
        if (index == first) {
            index = second;
        } else {
            index = first;
        }
    }
    return false;
}

// Повторное хеширование всех ключей, включая вытесненный элемент
void rebuildCuckooTable(CuckooHashTable& table, int newCapacity, const CuckooEntry* extra) {
    // Сохраняем также последний вытесненный элемент
    unsigned int newSeed = table.seed;
    while (true) {
        for (int attempt = 0; attempt < 8; attempt++) {
            newSeed++;
            CuckooEntry* newEntries = new CuckooEntry[newCapacity]();
            bool success = true;
            for (int i = 0; i < table.capacity && success; i++) {
                if (table.entries[i].occupied) {
                    CuckooEntry entry = table.entries[i];
                    success = placeCuckooEntry(newEntries, newCapacity, newSeed, entry);
                }
            }
            if (success && extra != nullptr) {
                CuckooEntry entry = *extra;
                success = placeCuckooEntry(newEntries, newCapacity, newSeed, entry);
            }
            if (success) {
                delete[] table.entries;
                table.entries = newEntries;
                table.capacity = newCapacity;
                table.seed = newSeed;
                table.restructures++;
                return;
            }
            delete[] newEntries;
        }
        newCapacity *= 2;
    }
}

// Увеличение вместимости таблицы
void restructureCuckooTable(CuckooHashTable& table) {
    // Повторно вставляем ключи в удвоенный массив
    rebuildCuckooTable(table, table.capacity * 2, nullptr);
}

// Добавление элемента с хешированием кукушки
void cuckooInsert(CuckooHashTable& table, const string& key, int value) {
    // Перед вставкой проверяем наличие ключа
    int first, second;
    cuckooPositions(key, table.capacity, table.seed, first, second);
    if (table.entries[first].occupied && table.entries[first].key == key) {
        table.entries[first].value = value;
        return;
    }
    if (table.entries[second].occupied && table.entries[second].key == key) {
        table.entries[second].value = value;
        return;
    }
    CuckooEntry entry = {key, value, true};
    if (!placeCuckooEntry(table.entries, table.capacity, table.seed, entry)) {
        rebuildCuckooTable(table, table.capacity, &entry);
    }
    table.size++;
    if (static_cast<long long>(table.size) * 10 >= static_cast<long long>(table.capacity) * 9) {
        restructureCuckooTable(table);
    }
}

// При поиске проверяются только две позиции
int cuckooGet(const CuckooHashTable& table, const string& key) {
    // Достаточно проверить две возможные ячейки
    int first, second;
    cuckooPositions(key, table.capacity, table.seed, first, second);
    if (table.entries[first].occupied && table.entries[first].key == key) {
        return table.entries[first].value;
    }
    if (table.entries[second].occupied && table.entries[second].key == key) {
        return table.entries[second].value;
    }
    return -1;
}

// Вывод ячеек таблицы кукушки
void printCuckooTable(const CuckooHashTable& table) {
    // Отдельно показываем свободные позиции
    for (int i = 0; i < table.capacity; i++) {
        cout << i << ": ";
        if (table.entries[i].occupied) {
            cout << "[" << table.entries[i].key << ": " << table.entries[i].value << "]";
        } else {
            cout << "пусто";
        }
        cout << endl;
    }
}
