#include "DataName.h"

// Поиск структуры по типу и имени, как в первой лабораторной
DataName* findData(DataName* data, char type, const string& name) {
    // У каждого имени свои указатели на элементы структуры
    while (data) {
        if (data->type == type && data->name == name) return data;
        data = data->next;
    }
    return nullptr;
}

// Создание новой структуры и добавление в список имен
DataName* addData(DataName*& data, char type, const string& name) {
    DataName* current = new DataName{}; // Указатели и пустой стек инициализируются нулями
    try {
        current->name = name;
        current->type = type;
        if (type == 'E') current->set = new Set(100);
        if (type == 'A') current->array = new SimpleArray(100);
        if (type == 'H') {
            current->hash = new HashTable(10);
            current->cuckoo = new CuckooHashTable(10);
        }
        if (type == 'L') current->cache = new LFUCache(10);
    } catch (...) {
        deleteData(current);
        throw;
    }
    // Сначала заканчиваем создание, затем связываем с общим списком
    current->next = data;
    data = current;
    return current;
}

// Освобождение всех именованных структур
void deleteData(DataName*& data) {
    // Сохраняем следующий узел до удаления текущего
    while (data) {
        DataName* current = data;
        data = data->next;
        clearStack(current->stack);
        delete current->set;
        delete current->array;
        freeTree(current->tree);
        delete current->hash;
        delete current->cuckoo;
        delete current->cache;
        delete current;
    }
}
