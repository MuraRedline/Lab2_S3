#include "hash_table.h"

// Создание пустой хеш-таблицы
HashTable::HashTable(int cap) {
    buckets = nullptr;
    capacity = 0;
    size = 0;
    restructures = 0;
    // Выделяем массив пустых бакетов
    initHashTable(*this, cap);
}

// Удаление хеш-таблицы
HashTable::~HashTable() {
    // Освобождаем цепочки и массив указателей
    deleteHashTable(*this);
}

// Освобождение памяти хеш-таблицы
void deleteHashTable(HashTable& table) {
    // В каждом бакете удаляем отдельный список
    for (int i = 0; i < table.capacity; i++) {
        HashNode* current = table.buckets[i];
        while (current != nullptr) {
            HashNode* temp = current;
            current = current->next;
            delete temp;
        }
    }
    delete[] table.buckets;
    table.buckets = nullptr;
    table.capacity = 0;
    table.size = 0;
    table.restructures = 0;
}

// Инициализация хеш-таблицы
void initHashTable(HashTable& table, int capacity) {
    // Выделяем новую память до удаления прежней
    if (capacity <= 0) {
        throw string("Вместимость должна быть положительной.");
    }
    HashNode** buckets = new HashNode*[capacity]();
    deleteHashTable(table);
    table.buckets = buckets;
    table.capacity = capacity;
}

// Хеш-функция для метода цепочек и множества
int hashFunction(const string& key, int capacity) {
    // Удерживаем индекс в пределах вместимости
    unsigned long long hash = 0;
    for (unsigned char ch : key) {
        hash = (hash * 31 + ch) % capacity;
    }
    return static_cast<int>(hash);
}

// Реструктуризация при заполнении на 90 процентов
void restructureHashTable(HashTable& table) {
    // Переносим существующие узлы в новые бакеты
    int newCapacity = table.capacity * 2;
    HashNode** newBuckets = new HashNode*[newCapacity]();
    for (int i = 0; i < table.capacity; i++) {
        HashNode* current = table.buckets[i];
        while (current != nullptr) {
            HashNode* next = current->next;
            int index = hashFunction(current->key, newCapacity);
            current->next = newBuckets[index];
            newBuckets[index] = current;
            current = next;
        }
    }
    delete[] table.buckets;
    table.buckets = newBuckets;
    table.capacity = newCapacity;
    table.restructures++;
}

// Добавление элемента с разрешением коллизий методом цепочек
void hashTableInsert(HashTable& table, const string& key, int value) {
    // Сначала проверяем, есть ли уже такой ключ
    if (table.capacity == 0) {
        initHashTable(table, 10);
    }
    int index = hashFunction(key, table.capacity);
    HashNode* current = table.buckets[index];
    while (current != nullptr) {
        if (current->key == key) {
            current->value = value;
            return;
        }
        current = current->next;
    }
    HashNode* newNode = new HashNode{key, value, table.buckets[index]};
    table.buckets[index] = newNode;
    table.size++;
    if (static_cast<long long>(table.size) * 10 >= static_cast<long long>(table.capacity) * 9) {
        restructureHashTable(table);
    }
}

// Поиск элемента в цепочке
int hashTableGet(const HashTable& table, const string& key) {
    // Ищем только в цепочке выбранного бакета
    if (table.capacity == 0) return -1;
    int index = hashFunction(key, table.capacity);
    HashNode* current = table.buckets[index];
    while (current != nullptr) {
        if (current->key == key) {
            return current->value;
        }
        current = current->next;
    }
    return -1;
}

// Вывод всех цепочек таблицы
void printHashTable(const HashTable& table) {
    // Показываем все узлы каждой цепочки
    for (int i = 0; i < table.capacity; i++) {
        cout << i << ": ";
        HashNode* current = table.buckets[i];
        while (current != nullptr) {
            cout << "[" << current->key << ": " << current->value << "] -> ";
            current = current->next;
        }
        cout << "nullptr" << endl;
    }
}
